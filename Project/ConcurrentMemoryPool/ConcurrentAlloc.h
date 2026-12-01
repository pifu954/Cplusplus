#pragma once

#include "Common.h"
#include "ThreadCache.h"
#include "PageCache.h"

static void* ConcurrentAlloc(size_t size)
{
	if (size > MAX_BYTES)
	{
		size_t alignSize = SizeClass::AlignUp(size);
		size_t kpage = alignSize >> PAGE_SHIFT;

		PageCache::GetInstance()->_pageMtx.lock();
		Span* span = PageCache::GetInstance()->NewSpan(kpage);
		span->_isUse = true;   // FIX: 大块 span 也必须标记为在用
		span->_objSize = size;
		PageCache::GetInstance()->_pageMtx.unlock();

		void* ptr = (void*)(span->_pageId << PAGE_SHIFT);
		return ptr;
	}
	else
	{
		// 通过 TLS 让每个线程无锁的获取自己专属的 ThreadCache 对象
		if (TLS_ThreadCache == nullptr)
		{
			static ObjectPool<ThreadCache> tcPool;
			//TLS_ThreadCache = new ThreadCache;
			TLS_ThreadCache = tcPool.New();
		}

		//cout << std::this_thread::get_id() << " : " << TLS_ThreadCache << endl;
		return TLS_ThreadCache->Allocate(size);
	}
}

static void ConcurrentFree(void* ptr)
{
	Span* span = PageCache::GetInstance()->MapObjectToSpan(ptr);
	size_t size = span->_objSize;

	if (size > MAX_BYTES)
	{
		PageCache::GetInstance()->_pageMtx.lock();
		PageCache::GetInstance()->ReleaseSpanToPageCache(span);
		PageCache::GetInstance()->_pageMtx.unlock();
	}
	else
	{
		assert(TLS_ThreadCache);
		TLS_ThreadCache->DeAllocate(ptr, size);
	}
}