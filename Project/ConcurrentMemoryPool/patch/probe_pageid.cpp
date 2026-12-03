// probe_pageid.cpp —— 缺陷 1（页号映射只覆盖 4GB）的最小复现 / 回归测试
//
// 用法（工程根目录，和 PageCache.cpp 等一起编）：
//   cmake --build build --target probe
//   build\probe.exe
//
// 期望输出（修好之后，进程退出码 0）：
//   max page id = 226xxxxxxxx, 4GB capacity = 524288, covered = NO
//   alloc/free 100000 次, ok
//
// 注意：covered = NO 是"正常"的 —— 它正是在说明页号早已超出单层数组的容量。
// 未修时：第一轮分配就会崩在 _idSpanMap.set() 的越界写里（0xC0000005）。
//
// 只用小块路径（<= 256KB）：大块路径另外有一个 _isUse 的问题，
// 会干扰本探针的判断，见 DESIGN.md 缺陷 2。

#include <cstdio>
#include <cstdlib>
#include <vector>

#include "ConcurrentAlloc.h"

int main()
{
	std::setvbuf(stdout, nullptr, _IONBF, 0);
#if defined(_WIN32)
	SetConsoleOutputCP(CP_UTF8);
#endif

	PAGE_ID maxId = 0;
	const unsigned long long capacity = 1ull << (32 - PAGE_SHIFT);   // 原 PageMap1 的容量

	std::vector<void*> held;
	held.reserve(2000);
	for (int i = 0; i < 2000; ++i)
	{
		void* p = ConcurrentAlloc((16 + i) % 4096 + 1);
		if (p == nullptr)
		{
			std::printf("FAIL: ConcurrentAlloc returned null\n");
			return 1;
		}
		PAGE_ID id = reinterpret_cast<PAGE_ID>(p) >> PAGE_SHIFT;
		if (id > maxId) maxId = id;
		held.push_back(p);
	}

	std::printf("max page id = %llu, 4GB capacity = %llu, covered = %s\n",
		static_cast<unsigned long long>(maxId), capacity,
		(static_cast<unsigned long long>(maxId) < capacity) ? "YES" : "NO");

	for (void* p : held)
		ConcurrentFree(p);
	held.clear();

	// 反复分配/释放，覆盖 ThreadCache -> CentralCache -> PageCache 全路径
	for (int round = 0; round < 100; ++round)
	{
		std::vector<void*> v;
		v.reserve(1000);
		for (int i = 0; i < 1000; ++i)
			v.push_back(ConcurrentAlloc((16 + i) % 4096 + 1));
		for (void* p : v)
			ConcurrentFree(p);
	}

	std::printf("alloc/free 100000 次, ok\n");

	if (static_cast<unsigned long long>(maxId) >= capacity)
	{
		std::printf("\n说明：页号已超出单层页表容量，说明当前用的是能处理 64 位页号的映射\n");
		std::printf("      （PageMap64）。如果这里换成 TCMalloc_PageMap1<32-PAGE_SHIFT>，\n");
		std::printf("      上面的 set() 会写到数组外面，进程直接崩。\n");
	}
	return 0;
}
