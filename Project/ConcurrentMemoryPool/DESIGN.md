# DESIGN —— 设计说明与缺陷清单

> 这份文档的用途不是"介绍项目"，是**面试被追问时你脑子里那套东西**。
> 每一节都按"为什么这么设计 / 代价是什么 / 换个方案会怎样"来写。
> 缺陷部分的每一条都标注了「怎么确认的」，没确认的写"待确认"，不要背。

---

## 一、一次分配发生了什么

以 `ConcurrentAlloc(100)` 为例，完整路径：

1. `SizeClass::AlignUp(100)` → 104（`bytes <= 128` 走 8 字节对齐）
2. `SizeClass::Index(104)` → `((104+7)>>3)-1` = **桶 12**
3. `TLS_ThreadCache` 为空 → 从 `ObjectPool<ThreadCache>` 取一块，构造，绑定到本线程
4. `ThreadCache::_freeLists[11]` 非空 → `Pop()` 返回，**全程无锁**
5. 链表为空 → `FetchFromCentralCache(11, 112)`
   - 慢启动：`batchNum = min(MaxSize, NumMoveSize(112))`，一开始只要 1 个，每申请一次 `MaxSize += 1`，上限 512（小块）/ 2（大块）
6. `CentralCache::FetchRangeObj` → 加桶锁 → `GetOneSpan`
7. 桶里没有空闲 span → **先解桶锁**，再拿 `_pageMtx` → `PageCache::NewSpan(1 page)`
8. `NewSpan` 找不到正好 1 页的 span → 从更大的桶里切一个，剩下的挂回对应桶
9. 都没有 → 向 OS 要 128 页（1MB），切成 span 再递归
10. 把 span 按 112 字节切成一串自由链表，挂到桶上，回填给 ThreadCache

**关键设计点**：第 7 步先解桶锁再拿页锁，是为了避免"持有桶锁等页锁"的死锁与长阻塞；代价是这次分配可能重复进入 `NewSpan`，需要靠 `_spanLists` 的语义保证幂等。

## 二、锁与数据归属

| 结构 | 谁保护 | 临界区长度 | 备注 |
| --- | --- | --- | --- |
| `ThreadCache` | 不需要（线程私有） | 0 | 靠 `_declspec(thread)` / `thread_local` |
| `spanList::_mtx` | 每桶一把 | 短 | 只在 fetch/release 时持有 |
| `PageCache::_pageMtx` | 全局一把 | 中等 | `NewSpan` / `ReleaseSpanToPageCache` / 大块分配 |
| `PageMap` | 无 | — | 只写不删，读侧无锁；写入时由 `_pageMtx` 串行 |

**代价**：`PageCache` 一把大锁，是所有线程最终都要排队的地方；128 页的 span 一旦不够用，所有线程在这里串行。这也是为什么小块分配要把绝大部分请求停在第 4 步。

## 三、为什么按页切，而不是按对象向 OS 要

- OS 的分配粒度是页（4KB/8KB），按对象要会放大几十倍的元数据开销，且缺页次数暴涨
- 页是"可以合并"的最小单位：span 的 `_n` 页相邻就能合并，这是 `ReleaseSpanToPageCache` 存在的前提
- 8KB 页的选择是个折中：页越大，合并次数越少、元数据越省，但内部碎片越严重（一个 8KB 页里只放了 1 个 100 字节对象也是 8KB）

**面试可能追**：为什么不是 4KB？—— 因为页号（`pageId`）要能塞进映射结构，页越小页号越大，单层映射越吃内存；而且 4KB 时合并的循环次数翻倍。

## 四、缺陷清单（按严重程度）

### 缺陷 1（致命）：页号映射只覆盖 4GB，x64 上越界写

`PageCache.h`：

```cpp
TCMalloc_PageMap1<32 - PAGE_SHIFT> _idSpanMap;   // 1 << (32-13) = 524288 个槽位
```

`PageMap.h` 的 `set()` **没有边界检查**：

```cpp
void set(Number k, void* v) { array_[k] = v; }
```

`BITS = 32 - 13 = 19`，能表示的页号上限是 2^19，也就是 **2^19 × 8KB = 4GB 地址空间**。

**怎么确认的**：在 `SystemAlloc` 里打印 `VirtualAlloc` 的返回值和页号，本机实测：

```
[sysalloc] kpage=512  ptr=000001A5DAED0000  pageid=221173608  hi_bits=421
```

页号 2.2 亿 ≫ 52 万，`array_[221173608]` 写到 4MB 数组以外 → `0xC0000005` 访问越界。

**为什么你以前没发现**：`VirtualAlloc(nullptr, ...)` 的返回地址取决于进程布局，有时落在 4GB 以下就"碰巧"正常。这不是"跑得慢"，是**随机崩**。

**修法**：`patch/PageMap64.h`，三级 12 位基数树，36 位页号，用 `ObjectPool` 分配节点（避免污染被测分配器自己的统计）。改两行：

```diff
-#include "PageMap.h"
+#include "PageMap.h"
+#include "PageMap64.h"
-TCMalloc_PageMap1<32 - PAGE_SHIFT> _idSpanMap;
+PageMap64 _idSpanMap;
```

> 面试价值：这条能讲出"为什么单层映射在 32 位时代成立、到 64 位必须换基数树"，以及"tcmalloc 为什么有 PageMap1/2/3 三套"。这是**别人不会问到、但一讲就显水平**的点。

### 缺陷 2（严重）：大块 span 没有标记 `_isUse`，可能被合并吞掉

`ConcurrentAlloc.h` 的 >256KB 分支：

```cpp
Span* span = PageCache::GetInstance()->NewSpan(kpage);
span->_objSize = size;          // 只有这一句，没有 span->_isUse = true;
```

对比 `CentralCache::GetOneSpan()` 里是明确写了 `span->_isUse = true;` 的。

`ReleaseSpanToPageCache` 合并时的判据正是 `prevSpan->_isUse` / `nextSpan->_isUse`：

```cpp
if (prevSpan->_isUse == true) break;   // 相邻 span 在用，停止合并
```

于是场景是：A、B 两个 >256KB 的分配恰好相邻（从同一个 1MB 兆块里切出来的，很容易），释放 A 时 B 的 `_isUse == false`，合并逻辑把 B 的页并进 A 的 span，A 被挂回空闲链表；下次分配就可能把 B 正在用的内存再发出去。

**已复现，已修复。**

复现：连续申请 256 个 `ConcurrentAlloc(300 * 1024)`，再逐个释放——**正序、逆序都崩**：

`
-- alloc 256 x 300KB
-- free
M0=-1073741819        # 0xC0000005
`

逐帧推断（未挂调试器）：释放第一个大块时 `prevSpan` 是相邻的**活 span**，它 `_isUse == false`，于是被当成空闲 span `Erase` + `_spanPool.Delete`；它的 `Span` 对象回到对象池、随后被复用，后续释放就拿不到正确的 span 了。

修复（一行）：

`diff
  Span* span = PageCache::GetInstance()->NewSpan(kpage);
+ span->_isUse = true;
  span->_objSize = size;
`

加上这一行之后，同样的测试两种顺序都正常结束（`M0=0` / `M1=0`）。

> 这条是**从代码读出来的推断 → 写复现程序 → 一行修好**的完整闭环。面试时按这个顺序讲，比念缺陷列表有用得多。

### 缺陷 3（阻塞）：Linux 编译不过

`Common.h`：

```cpp
#ifdef _WIN32
	typedef size_t PAGE_ID;
#else
	// Linux...
#endif

inline static void* SystemAlloc(size_t kpage)
{
#ifdef _WIN32
	void* ptr = VirtualAlloc(...);    // ptr 在 #ifdef 里面声明
#else
	// Linux下使用brk mmap等
#endif
	if (ptr == nullptr) throw std::bad_alloc();   // Linux 下 ptr 未声明
```

除了 `PAGE_ID` 未定义、`ptr` 未声明，还有：

- `ThreadCache.h` 用 `_declspec(thread)`，MSVC 专有 → 改 `thread_local`
- `ThreadCache.cpp` 的 `min(...)` 未加 `std::`，Windows 上靠 `<windows.h>` 的 `min` 宏编译通过，Linux 上直接报错
- 源码是 GBK，GCC 按 UTF-8 读会报 stray bytes

完整补丁见 [PORTING_LINUX.md](PORTING_LINUX.md)。

### 缺陷 4（中）：`PAGE_SHIFT` 与实际移位脱钩

```cpp
// Common.h
void* ptr = VirtualAlloc(nullptr, kpage << 13, ...);        // 硬编码 13
// ObjectPool.hpp
_memory = (char*)SystemAlloc(_remainBytes >> 13);            // 硬编码 13
```

全项目 `PAGE_SHIFT` 出现了，但这两处没用它。一旦按 Linux 的建议把 `PAGE_SHIFT` 改成 12，这两处会**静默**按 8KB 算，行为不可预测（不会编译报错）。

**修法**：全部改成 `<< PAGE_SHIFT` / `>> PAGE_SHIFT`，并且 `constexpr` 化。

### 缺陷 5（中）：释放大块时把字节数当页数

`PageCache.cpp`：

```cpp
if (span->_n > NPAGES - 1)
{
    size_t size = span->_objSize;             // 这是字节数
    void* ptr = (void*)(span->_pageId << PAGE_SHIFT);
    SystemFree(ptr, size);                    // 但这里要的是页数
```

Windows 上 `VirtualFree(ptr, 0, MEM_RELEASE)` 忽略第二个参数，所以**看不出来**；Linux 上 `munmap(ptr, kpage << PAGE_SHIFT)` 会按错误的长度解映射。这正是"Windows 上能跑，一上 Linux 就炸"的典型。

**修法**：`SystemFree(ptr, span->_n);`

## 五、"我担心过但排除了"——面试里比缺陷更值钱

1. **`MapObjectToSpan` 不加锁，安全吗？**
   安全。`PageMap` 的映射只会被覆盖成"同一块地址的新主人"，不会删除；`free` 时拿到的 span 一定是对的那一个。真正的风险是缺陷 1 那种越界写。

2. **`spanList` 的 `_head` 是 `new Span` 出来的，会泄漏吗？**
   不会。进程生命周期内一直在用；`spanList` 是静态对象，析构时 `_head` 没释放，属于"故意不释放"。

3. **`FreeList::Pop(start, end, n)` 里 `n > Size()` 怎么办？**
   `assert(n <= _size)` 兜底；Release 构建下会越界。目前调用点 `ListTooLong` 用的是 `MaxSize()`，而 `DeAllocate` 的触发条件是 `Size() >= MaxSize()`，所以恰好安全——但这是个**隐式契约**，应该加 `const` 版本或返回实际数量。

4. **慢启动的 `MaxSize` 只增不减，会不会让线程缓存越攒越多？**
   会。没有上限回退机制，长期运行的进程里 ThreadCache 可能持有比必要更多的对象（这也是 tcmalloc 有 scavenger 线程定期回收的原因）。当前实现没有。

5. **`_idSpanMap` 里 `_n` 页 span 只映射了首尾两页（释放路径），中间页呢？**
   `NewSpan` 切分时把 `kspan` 的每一页都 `set` 了，所以 `free` 一个中间地址也能查到。但 `ReleaseSpanToPageCache` 合并后**没有清理**被删 span 的旧映射——`prevSpan`/`nextSpan` 已经被 `_spanPool.Delete`，`PageMap` 里仍指向它们。这是**待确认**的悬垂指针风险：如果之后有代码按旧页号 `get`，会拿到已被回收复用的 `Span`。

## 六、下一步（按优先级）

- [x] ~~写 `test_pagemap.cpp`~~（已由 `patch/probe_pageid.cpp` 覆盖）
- [x] ~~写 `test_bigmerge.cpp`：构造两个相邻大块，验证缺陷 2~~（已用 256×300KB 批量释放复现并修复）
- [ ] 把 `_objSize` / `_n` 的语义写进注释（现在的命名极易混淆）
- [ ] 打开 ASan 跑一遍基准（`-DMP_SANITIZE=address`），缺陷 5 这类一定会被抓到
- [ ] TSan 跑一遍 16 线程基准（Linux）
