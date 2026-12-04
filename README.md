# Cplusplus

C++ 练习与实战项目。绝大部分目录是按月份归档的 LeetCode 题解，**唯一值得看的是下面这个项目**。

## 🔧 ConcurrentMemoryPool —— 高并发内存分配器

三层缓存（线程私有 / 中心 / 页）+ span 页级管理 + 三级基数树页号映射，接口对齐 `malloc/free`。

- **单线程比 CRT malloc 快 8×，16 线程快 24×**，内存占用只有一半
- 修过一个 x64 上必现的越界写：单层页表只覆盖 4GB 地址空间，而 `VirtualAlloc` 返回的地址普遍在 TB 级
- 带基准数据、回归测试、和一份写清楚"哪里还没做好"的缺陷清单

5 次运行取中位数（2026-12-04，Win11 / MSVC 19.43 / 16 逻辑核）：

| allocator | threads | Mops/s | P50 |
| --- | --- | --- | --- |
| cruntime malloc | 1 | 0.71 | 20.0 ns |
| **ConcurrentAlloc** | 1 | **5.66** | 10.0 ns |
| **ConcurrentAlloc** | 16 | **17.01** | — |

> 16 线程下 CRT malloc 掉到 0.72 Mops/s（锁竞争），这就是这个项目存在的意义。

[设计说明](Project/ConcurrentMemoryPool/DESIGN.md) ·
[基准方法](Project/ConcurrentMemoryPool/BENCHMARK.md) ·
[怎么跑起来](Project/ConcurrentMemoryPool/README.md)

## 其他目录

`2024_3` ~ `2025_7`：按月份归档的 LeetCode、STL 复现等练习代码，未整理，可忽略。
