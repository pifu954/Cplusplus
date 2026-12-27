# ConcurrentMemoryPool

一个 C++17 的高并发内存分配器：三层缓存（线程私有 / 中心 / 页）+ 页级 span 管理 + 三级基数树页号映射。思路参考 tcmalloc，实现独立完成。

**它解决什么问题**：多线程下 `malloc/free` 的竞争落在全局堆锁上，吞吐随线程数上升反而下降。这里把绝大部分分配变成线程私有的无锁操作，只有跨线程的内存流动才加锁。

**当前状态**（2026-12-27）：Windows / MSVC 与 Linux / GCC 均可编译、可跑基准。Linux 侧：ctest 2/2、ASan 通过、TSan 0 warning。

---

## 架构

```mermaid
flowchart LR
    A[应用线程] -->|alloc ≤ 256KB| B[ThreadCache<br/>每线程私有，无锁]
    B -->|自由链表为空| C[CentralCache<br/>按 size class 分桶，桶锁]
    C -->|没有空闲 span| D[PageCache<br/>全局页管理，一把大锁]
    D -->|缺页| E[SystemAlloc<br/>VirtualAlloc / mmap]

    A -->|alloc > 256KB| D
    F[释放] -->|小块| B
    F -->|大块| D

    D --> G[PageMap: pageId → Span*<br/>用于 free 时反查对象属于哪个 span]
```

三条不变量，读懂代码只需要记住它们：

1. **一个 span 要么在某个链表中（空闲），要么被某处持有（使用中），不存在中间态。**
2. `PageMap` 里记录的映射是"页号 → 拥有它的 span"，`free(ptr)` 靠它反查。
3. 只有 `PageCache::_pageMtx` 保护页级别的结构；size class 桶各有自己的 `_mtx`。

## 快速开始

### Windows（MSVC 2022 + Ninja）

必须在 **cmd.exe** 里先初始化 MSVC 环境（PowerShell 里执行 .bat 不会保留环境变量）：

```bat
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
cd /d <本目录>
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DMP_UTF8_SOURCES=ON
cmake --build build
build\bench.exe 50000 3
build\probe.exe
```

> 不要用 `-G "Visual Studio 17 2022"`：CMake 靠 `vswhere` 找 VS，而部分机器上 VS 没在 Installer 注册，
> 会报 `could not find any instance of Visual Studio`。Ninja + vcvars 不依赖这套注册信息。

### Linux（GCC 11.4 / Ubuntu 22.04）

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DMP_UTF8_SOURCES=ON
cmake --build build -j2
ctest --test-dir build --output-on-failure
./build/bench 10000 1
```

### 带检查构建

```bash
cmake -B build-asan -DMP_SANITIZE=address -DMP_UTF8_SOURCES=ON && cmake --build build-asan -j
cmake -B build-tsan -DMP_SANITIZE=thread  -DMP_UTF8_SOURCES=ON && cmake --build build-tsan -j
```

> TSan 只有 GCC/Clang 支持；MSVC 上 `-DMP_SANITIZE=thread` 会直接报错拒绝。

## 基准数据

本机实测（2026-12-04，Windows 11 / MSVC 19.43 / 16 逻辑核 / Ninja + RelWithDebInfo，命令行 `build\bench.exe 50000 3`，**连跑 5 次取中位数**）：

| allocator | threads | Mops/s | peakRSS(MB) | mean(ns) | P50(ns) | P99(ns) | P999(ns) |
| --- | --- | --- | --- | --- | --- | --- | --- |
| cruntime malloc | 1 | 0.71 | 154.4 | 268.4 | 20.0 | 5300.0 | 28493.6 |
| **ConcurrentAlloc** | 1 | **5.66** | 201.3 | 52.4 | 10.0 | 1663.1 | 2855.4 |
| cruntime malloc | 8 | 1.37 | 1115.2 | — | — | — | — |
| **ConcurrentAlloc** | 8 | **10.63** | 792.9 | — | — | — | — |
| cruntime malloc | 16 | 0.72 | 2364.4 | — | — | — | — |
| **ConcurrentAlloc** | 16 | **17.01** | 963.8 | — | — | — | — |

5 次原始数据（Mops/s）：

- 16 线程 ConcurrentAlloc：`17.09 / 13.59 / 17.37 / 16.06 / 17.01` → 中位数 **17.01**
- 16 线程 CRT malloc：`0.64 / 1.01 / 0.98 / 0.69 / 0.72` → 中位数 **0.72**
- 1 线程 ConcurrentAlloc：`5.67 / 5.78 / 5.42 / 5.55 / 5.66` → 中位数 **5.66**

单次波动约 ±12%，取中位数是为了不挑"最好看的那一次"。延迟列是单线程、5 万次采样的结果。

读法：**单线程快约 8×，16 线程快约 24×，RSS 只有 CRT 的一半**（按 8KB 页整块发放，不产生堆元数据碎片）。CRT malloc 随线程数上升反而变慢（0.71 → 0.72，8 线程时 1.37 是内存分配器内部的 arena 竞争），这就是这个项目存在的意义。

⚠️ 这组数字是在应用了 [PageMap64.h](PageMap64.h) 之后测的。原实现的页号映射只覆盖 4GB 地址空间，在 x64 上会直接崩，详见 [DESIGN.md](DESIGN.md) 缺陷 1。

### Linux 实测（2026-12-27）

阿里云 ECS 2 vCPU / 2 GiB，Ubuntu 22.04，GCC 11.4.0，Ninja，RelWithDebInfo；`./build/bench 10000 1`（单线程）：

| allocator | threads | Mops/s | peakRSS(MB) | mean(ns) | P50(ns) | P99(ns) | P999(ns) |
| --- | --- | --- | --- | --- | --- | --- | --- |
| cruntime malloc | 1 | 0.31 | 26.4 | 2271.2 | 2812.1 | 5821.9 | 57544.9 |
| **ConcurrentAlloc** | 1 | **0.86** | 51.5 | 208.2 | 12.0 | 2530.5 | 45455.6 |

> 2 vCPU 云服务器，CPU 与上面的 Windows 本机不同，**不能直接比**；这一组只证明 Linux 移植后行为一致（吞吐约 2.8×，P50 低两个数量级）。
> Sanitizer：ASan `bench 10000 1` 无报错；TSan `bench 5000 1` **0 warning**（插桩下数字不可比）。
复现：

```bat
cmake -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo && cmake --build build
build\bench.exe 50000 3
```

## 已知问题

| # | 问题 | 影响 | 状态 |
| --- | --- | --- | --- |
| 1 | 页号映射只覆盖 4GB（`PageMap1<32-PAGE_SHIFT>`），x64 上 `set()` 越界写 | 直接崩溃，且是否触发取决于地址 | 已修（`PageMap64.h`） |
| 2 | 大块（>256KB）span 未置 `_isUse=true`，被页合并吞掉相邻活对象 | 释放大块必崩 | 已修（一行，见 [DESIGN.md](DESIGN.md) 缺陷 2） |
| 3 | 源码 GBK，Linux 编译不过 | 无法跨平台 | 已修（转 UTF-8；`tests/test_pagemap.cpp` 另为 UTF-16→UTF-8） |
| 4 | `SystemAlloc` 用 `kpage << 13` 硬编码，与 `PAGE_SHIFT` 脱钩 | 改页大小时静默出错 | 已修（改 `PAGE_SHIFT`） |
| 5 | 大块 span 释放时把字节数当页数传给 `SystemFree` | Windows 上被忽略，Linux 上 munmap 长度错 | 已修（传 `span->_n`） |
| 6 | `PageCache::NewSpan` 切分路径用裸 `new Span`，未走对象池 → LSan 报 leak | 30+ 个 Span 永不回收 | 已修（改 `_spanPool.New()`） |

完整分析和验证过程见 [DESIGN.md](DESIGN.md)。

## 目录

```
CMakeLists.txt          构建（含 ASan/TSan 开关、GBK/UTF-8 处理）
bench/latency_bench.cpp 吞吐 / 延迟分位 / 内存放大
DESIGN.md               设计说明与缺陷清单（面试深挖底稿）
BENCHMARK.md            评测方法论：为什么这么测、哪些坑
PORTING_LINUX.md        Linux 移植补丁（12.20 用）
PageMap64.h             64 位安全的页号映射
bench/probe_pageid.cpp   缺陷 1 的回归测试
```

## 许可

个人学习项目，自用。
