#pragma once

#include "Common.h"
#include "ObjectPool.hpp"
#include "PageMap.h"

class PageCache
{
public:
	static PageCache* GetInstance()
	{
		return &_sInst;
	}

	Span* NewSpan(size_t k);

	// 获取从对象到span的映射
	Span* MapObjectToSpan(void* obj);

	// 释放空闲span回到Pagecache，并合并相邻的span
	void ReleaseSpanToPageCache(Span* span);

private:
	PageCache() {};
	PageCache(const PageCache&) = delete;
	PageCache& operator=(const PageCache&) = delete;

	static PageCache _sInst;
	spanList _spanLists[NPAGES];
	ObjectPool<Span> _spanPool; // 替换new和delete

	// std::unordered_map<PAGE_ID, Span*> _idSpanMap;
	// std::map<PAGE_ID, Span*> _idSpanMap;
	TCMalloc_PageMap1<32 - PAGE_SHIFT> _idSpanMap;

public:
	std::mutex _pageMtx;
};