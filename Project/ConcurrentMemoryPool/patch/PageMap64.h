#pragma once

#include <cstring>

#include "Common.h"
#include "ObjectPool.hpp"

// ---------------------------------------------------------------------------
// PageMap64：页号 -> Span* 的映射，64 位地址安全，三级基数树。
//
// 为什么不用原来的 TCMalloc_PageMap1<32 - PAGE_SHIFT>：
//   单层数组的长度是 1 << BITS，BITS = 32 - 13 = 19，只能覆盖
//   2^19 * 8KB = 4GB 的地址空间。而 x64 上 VirtualAlloc 返回的地址普遍在
//   0x1A5_xxxx_xxxx 这种 TB 级位置（实测页号 2.2e8 > 2^19），
//   PageMap1::set() 里 `array_[k] = v;` 没有任何边界检查，
//   直接写到 4MB 数组外面 —— 访问越界，进程随机崩在一行看不出来的代码上。
//
// 三级、每级 12 位，共 36 位页号：
//   Leaf 覆盖 4096 页 = 32MB；Mid 覆盖 4096 个 Leaf = 128GB；
//   Root 覆盖 4096 个 Mid = 512TB。8KB 页下完全够用。
//
// 每个节点 32KB，用 ObjectPool 分配（不进 global heap，
// 也就不会被被测分配器自己的统计污染）。
// 写入路径由 PageCache::_pageMtx 保护，读取路径无锁（与 tcmalloc 一致）。
// ---------------------------------------------------------------------------

class PageMap64
{
public:
	static const int PAGE_SHIFT_36 = 36;   // 我们支持的页号位宽
	static const int SHIFT_L1 = 24;
	static const int SHIFT_L2 = 12;
	static const int MASK = 0xFFF;         // 每级 12 位

	struct Leaf { Span* v[1 << 12]; };
	struct Mid  { Leaf* c[1 << 12]; };
	struct Root { Mid*  c[1 << 12]; };

	PageMap64() { _root = NewRoot(); }

	// 返回 nullptr 表示没有映射，或页号超出 36 位可表示的范围
	Span* get(PAGE_ID k) const
	{
		if ((k >> PAGE_SHIFT_36) != 0)
			return nullptr;
		const Mid* mid = _root->c[(k >> SHIFT_L1) & MASK];
		if (mid == nullptr)
			return nullptr;
		const Leaf* leaf = mid->c[(k >> SHIFT_L2) & MASK];
		if (leaf == nullptr)
			return nullptr;
		return leaf->v[k & MASK];
	}

	void set(PAGE_ID k, Span* span)
	{
		if ((k >> PAGE_SHIFT_36) != 0)
		{
			// 地址高到 36 位页号都放不下时，说明这个分配器已经不可信了，
			// 与其静默写坏内存，不如明确失败。
			assert(false && "page id out of 36-bit range");
			return;
		}
		Mid*& mid = _root->c[(k >> SHIFT_L1) & MASK];
		if (mid == nullptr)
			mid = NewMid();
		Leaf*& leaf = mid->c[(k >> SHIFT_L2) & MASK];
		if (leaf == nullptr)
			leaf = NewLeaf();
		leaf->v[k & MASK] = span;
	}

private:
	static Root* NewRoot()
	{
		static ObjectPool<Root> pool;
		Root* r = pool.New();
		memset(r, 0, sizeof(*r));
		return r;
	}

	static Mid* NewMid()
	{
		static ObjectPool<Mid> pool;
		Mid* m = pool.New();
		memset(m, 0, sizeof(*m));
		return m;
	}

	static Leaf* NewLeaf()
	{
		static ObjectPool<Leaf> pool;
		Leaf* l = pool.New();
		memset(l, 0, sizeof(*l));
		return l;
	}

	Root* _root;
};
