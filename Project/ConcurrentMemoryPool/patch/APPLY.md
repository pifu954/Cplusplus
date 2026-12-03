# 缺陷 1 补丁：页号映射（打到仓库里，约 15 分钟）

> 不打这个补丁，`bench` 里 `ConcurrentAlloc` 那几行根本跑不出来——进程会在
> `_idSpanMap.set()` 里越界写直接崩掉（`0xC0000005`）。
> 现象和原理见 [../DESIGN.md](../DESIGN.md) 缺陷 1。

---

## 第 0 步：全项目统一成 UTF-8（一次性，之后不会再有编码问题）

现在工程里其实有两种编码：老的 `.h/.cpp` 是 GBK，新加的 `bench/`、`patch/` 是 UTF-8。混在一起时 MSVC 会按 936 代码页去读 UTF-8 的中文注释，**可能把注释下一行吞掉**，然后报一堆莫名其妙的语法错误（例如 `error C3484: 返回类型前应为 ->`）。

**Windows PowerShell（在 `Project\ConcurrentMemoryPool` 下执行）：**

```powershell
$gbk  = [Text.Encoding]::GetEncoding(936)
$utf8 = New-Object Text.UTF8Encoding($false)
$strict = New-Object Text.UTF8Encoding($false, $true)

Get-ChildItem -Recurse -File | Where-Object { $_.Extension -in '.h', '.hpp', '.cpp' } | ForEach-Object {
    $bytes = [IO.File]::ReadAllBytes($_.FullName)
    try { $null = $strict.GetString($bytes); return } catch { }   # 已经是 UTF-8，跳过
    [IO.File]::WriteAllText($_.FullName, $gbk.GetString($bytes), $utf8)
    "converted: $($_.Name)"
}
```

**然后让 VS 也按 UTF-8 编**：`ConcurrentMemoryPool.vcxproj` 里找到四个 `<ClCompile>` 段，各加一行：

```xml
<AdditionalOptions>/utf-8 %(AdditionalOptions)</AdditionalOptions>
```

CMake 这边用 `-DMP_UTF8_SOURCES=ON`（默认已经是 UTF-8 就加上）。

> 为什么不干脆保持 GBK？因为 12/20 上 Linux 时 GCC 只认 UTF-8，早晚要转，越早转越省事。

## 第 1 步：确认 `PageMap64.h` 在工程根目录

`PageMap64.h` 已经在工程根目录（和 `PageMap.h` 同级），不需要再复制。

## 第 2 步：改 `PageCache.h` 两行

```diff
 #include "ObjectPool.hpp"
 #include "PageMap.h"
+#include "PageMap64.h"
```

```diff
-	TCMalloc_PageMap1<32 - PAGE_SHIFT> _idSpanMap;
+	PageMap64 _idSpanMap;
```

接口是兼容的（`get(k)` 返回 `Span*`，`set(k, span)`），`PageCache.cpp` 一行都不用改。

## 第 3 步：验证

```bat
cmake -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DMP_UTF8_SOURCES=ON
cmake --build build
build\probe.exe
build\bench.exe 50000 3
```

`probe.exe` 的期望输出：

```
max page id = 226103337, 4GB capacity = 524288, covered = NO
alloc/free 100000 次, ok
```

注意：**`covered = NO` 是正常的**——它就是在告诉你"页号早已超出 4GB 数组的容量"。
只要不再崩溃、并且最后 **退出码是 0**，就说明映射已经能正确处理 36 位页号了。

如果还想看"打补丁之前长什么样"，把 `PageCache.h` 的 `PageMap64` 改回 `TCMalloc_PageMap1<32 - PAGE_SHIFT>`，重新编 `probe`：会在第一行之后直接崩。

## 附：这个补丁为什么值得写进简历

- 它把一个"看起来能跑"的分配器从**随机崩**变成**确定性正确**，并且给出了可复现的判据
- 它能引出三层知识：32 位时代的单层映射为什么够用 → 64 位地址空间为什么必须换基数树 → tcmalloc 为什么准备了 PageMap1/2/3 三套
- 它是**你自己发现的**，不是教程里的第 12 章
---

# 补丁 2（一行）：大块 span 标记为在用

> 不打这个补丁，只要程序里出现 >256KB 的分配并释放，就会崩。

``diff
 // ConcurrentAlloc.h，> MAX_BYTES 的分支
  Span* span = PageCache::GetInstance()->NewSpan(kpage);
+ span->_isUse = true;
  span->_objSize = size;
``

验证方式：连续申请 256 个 ConcurrentAlloc(300 * 1024) 再逐个释放，改之前必崩，改之后正常结束。证据和推断过程见 [../DESIGN.md](../DESIGN.md) 缺陷 2。