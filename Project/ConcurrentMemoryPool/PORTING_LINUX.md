# PORTING_LINUX —— 12/20 拿到 Linux 机器那天照着做

> 现在（12/01）就能做完前两步，不需要 Linux。
> 全部做完大约 1.5 小时；如果遇到卡点，90 分钟原则优先。

---

## 0. 先明确一件事：这个项目在 Linux 上不是"跑得慢"，是**编译都过不去**

因为 `Common.h` 里 Linux 分支是空的：

```cpp
#ifdef _WIN32
	typedef size_t PAGE_ID;
#else
	// Linux...
#endif

inline static void* SystemAlloc(size_t kpage)
{
#ifdef _WIN32
	void* ptr = VirtualAlloc(...);     // ptr 只在 Windows 分支里声明
#else
	// Linux下使用brk mmap等
#endif
	if (ptr == nullptr) throw std::bad_alloc();   // ← Linux 下 ptr 未声明
	return ptr;
}
```

所以移植工作量集中在 **3 个文件**：`Common.h`、`ThreadCache.h`、`ThreadCache.cpp`，外加一个必须在 Windows 上就修掉的崩溃点（页号映射，见 `DESIGN.md` 缺陷 1）。

## 1. 源码转 UTF-8（Windows 上就能做）

GCC 默认按 UTF-8 读源码，GBK 的中文注释会报 `stray bytes in program`。

**Linux 上**：

```bash
cd Project/ConcurrentMemoryPool
mkdir -p /tmp/bak && cp *.h *.hpp *.cpp /tmp/bak/
for f in *.h *.hpp *.cpp bench/*.cpp; do
  iconv -f GBK -t UTF-8 "$f" > "$f.u8" && mv "$f.u8" "$f"
done
```

**Windows 上**（PowerShell，等价）：

```powershell
$gbk = [Text.Encoding]::GetEncoding(936)
$utf8 = New-Object Text.UTF8Encoding($false)
Get-ChildItem -File | Where-Object Extension -in '.h','.hpp','.cpp' | ForEach-Object {
  [IO.File]::WriteAllText($_.FullName, $gbk.GetString([IO.File]::ReadAllBytes($_.FullName)), $utf8)
}
```

转完把 `CMakeLists.txt` 里的 `MP_UTF8_SOURCES` 打开（`-DMP_UTF8_SOURCES=ON`），MSVC 和 GCC 就都按 UTF-8 编。

> ⚠️ 另一个更隐蔽的坑：**同一个工程里混着 GBK 和 UTF-8 文件**时，MSVC 在 936 代码页下会把 UTF-8 的中文注释按 GBK 解码，可能把注释下一行"吞掉"，然后报一堆看不懂的语法错误（我第一次就踩了：`error C3484: 返回类型前应为 ->`）。统一编码是唯一解法。

## 2. `Common.h`：补 Linux 分支

把文件头部的宏区块整体换成下面这版（`PAGE_SHIFT` 保持 13，用对齐映射解决 mmap 只保证 4KB 对齐的问题）：

```cpp
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>

static const int PAGE_SHIFT = 13;
static const std::size_t PAGE_SIZE = static_cast<std::size_t>(1) << PAGE_SHIFT;

#ifdef _WIN32
	#include <windows.h>
#else
	#include <sys/mman.h>
	#include <unistd.h>
#endif

// 64 位平台上页号就是 size_t；Windows/Linux 一致
typedef std::size_t PAGE_ID;

inline static void* SystemAlloc(std::size_t kpage)
{
	std::size_t bytes = kpage << PAGE_SHIFT;
	void* ptr = nullptr;

#ifdef _WIN32
	ptr = VirtualAlloc(nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
#else
	// mmap 只保证 4KB 对齐，而 ConcurrentAlloc 用 pageId << PAGE_SHIFT 反推地址，
	// 所以这里必须自己保证 PAGE_SIZE 对齐：多映射一页，取中间的对齐段，
	// 头尾多余的各自 munmap 掉（都是 4KB 对齐，可以安全解映射）。
	void* base = mmap(nullptr, bytes + PAGE_SIZE, PROT_READ | PROT_WRITE,
	                  MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if (base == MAP_FAILED)
	{
		ptr = nullptr;
	}
	else
	{
		std::uintptr_t raw = reinterpret_cast<std::uintptr_t>(base);
		std::uintptr_t aligned = (raw + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1);
		std::size_t head = static_cast<std::size_t>(aligned - raw);
		std::size_t tail = bytes + PAGE_SIZE - head - bytes;

		if (head) munmap(base, head);
		if (tail) munmap(reinterpret_cast<void*>(aligned + bytes), tail);

		ptr = reinterpret_cast<void*>(aligned);
	}
#endif

	if (ptr == nullptr)
		throw std::bad_alloc();
	return ptr;
}

inline static void SystemFree(void* ptr, std::size_t kpage)
{
#ifdef _WIN32
	(void)kpage;                       // MEM_RELEASE 不需要长度
	VirtualFree(ptr, 0, MEM_RELEASE);
#else
	munmap(ptr, kpage << PAGE_SHIFT);  // 注意：kpage 必须是页数，不是字节数
#endif
}
```

> 如果你不想写这段对齐逻辑，另一条路是把 `PAGE_SHIFT` 改成 12（4KB），mmap 天然满足对齐。代价是所有 size class 的页数计算都会变、8KB 页带来的合并优势变小。**建议先按 13 + 对齐做**，跑通之后再考虑要不要换。

## 3. `ThreadCache.h`：MSVC 专有的 TLS 写法

```diff
-static _declspec(thread) ThreadCache* TLS_ThreadCache = nullptr;
+static thread_local ThreadCache* TLS_ThreadCache = nullptr;
```

`thread_local` 在 MSVC 2015+ 和 GCC/Clang 上都支持，写一次两边通用。

## 4. `ThreadCache.cpp`：`min` 没加 `std::`

```diff
-size_t batchNum = min(_freeLists[index].MaxSize(), SizeClass::NumMoveSize(size));
+size_t batchNum = std::min(_freeLists[index].MaxSize(), SizeClass::NumMoveSize(size));
```

Windows 上能编过，是因为 `<windows.h>` 定义了 `min` 宏；Linux 上没有任何东西提供 `min`。顺带建议在 `Common.h` 里加 `using std::min;` 或者干脆全项目用 `std::min`。

> 顺带一句：`<windows.h>` 的 `min/max` 宏是 C++ 项目里的经典污染源。想彻底躲开就 `#define NOMINMAX` 再包含 `windows.h` —— 但那样就要把所有裸 `min` 都改掉。这个项目建议后者（改一遍，一劳永逸）。

## 5. 三处硬编码的 `13`

```diff
-void* ptr = VirtualAlloc(nullptr, kpage << 13, ...);
+std::size_t bytes = kpage << PAGE_SHIFT;

-_memory = (char*)SystemAlloc(_remainBytes >> 13);
+_memory = (char*)SystemAlloc(_remainBytes >> PAGE_SHIFT);
```

不改的话，`PAGE_SHIFT` 就只是个摆设，改页大小时会**静默**出错（不报错、不崩、数字不对）。

## 6. 释放大块时传错了参数（这条在 Linux 上才会爆炸）

`PageCache.cpp`：

```diff
 if (span->_n > NPAGES - 1)
 {
-    size_t size = span->_objSize;
     void* ptr = (void*)(span->_pageId << PAGE_SHIFT);
-    SystemFree(ptr, size);
+    SystemFree(ptr, span->_n);
```

Windows 上 `VirtualFree` 忽略长度参数所以看不出来；Linux 上会按"字节数当页数"去 `munmap`，长度大到离谱 → 直接崩或者把别人的映射解掉。

## 7. 页号映射必须换掉（否则 Linux 上 100% 崩）

见 `DESIGN.md` 缺陷 1。Linux 上 `mmap` 返回的地址比 Windows 还高，`PageMap1<19>` 必炸。

```diff
+#include "PageMap64.h"
-TCMalloc_PageMap1<32 - PAGE_SHIFT> _idSpanMap;
+PageMap64 _idSpanMap;
```

## 8. 构建与验证

```bash
cmake -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DMP_UTF8_SOURCES=ON
cmake --build build -j

# 1) 先跑通，看有没有崩
./build/bench 10000 1

# 2) 16 线程压一遍
./build/bench 50000 5

# 3) 地址检查（必须先过这一关再谈性能）
cmake -B build-asan -DMP_SANITIZE=address -DMP_UTF8_SOURCES=ON && cmake --build build-asan -j
./build-asan/bench 10000 1

# 4) 数据竞争检查
cmake -B build-tsan -DMP_SANITIZE=thread -DMP_UTF8_SOURCES=ON && cmake --build build-tsan -j
./build-tsan/bench 5000 1
```

### 验收标准（能勾选才算完）

- [ ] `cmake --build build` 零 error（warning 可以有，但要知道每一条是什么）
- [ ] `./build/bench 10000 1` 输出完整表格，进程退出码 0
- [ ] 16 线程跑 5 轮不崩
- [ ] ASan 构建下跑完无 report
- [ ] TSan 构建下跑完无 `data race`
- [ ] README 的数据表换成 Linux 实测值，并注明机器/编译器

### 卡住了怎么办

- **`mmap` 返回 `MAP_FAILED`**：先看 `errno`；如果是 `ENOMEM`，把 `bench` 的 ops 调小（32 线程 × 5 万 × 平均 4KB ≈ 6GB）
- **ASan 报 `heap-buffer-overflow`**：八成是缺陷 1 没修干净，或者 `_objSize`/`_n` 用混了
- **TSan 报 `TLS_ThreadCache` 的 race**：检查是不是还有地方用了 `_declspec`
- **编译报 `stray bytes`**：第 1 步没做干净，还有 GBK 文件
- **卡超过 90 分钟**：写进 README 的 Known issues，跳到下一项。**别为了一个构建脚本熬到凌晨。**
