#pragma once

#include "Common.h"
#include "ThreadCache.h"

static void* ConcurrentAlloc(size_t size)
{
	// 通过 TLS 让每个线程无锁的获取自己专属的 ThreadCache 对象
	if (TLS_ThreadCache == nullptr)
	{
		TLS_ThreadCache = new ThreadCache;
	}

	cout << std::this_thread::get_id() << " : " << TLS_ThreadCache << endl;
	return TLS_ThreadCache->Allocate(size);
}

static void ConcurrentFree(void* ptr, size_t size)
{
	assert(ptr);

	TLS_ThreadCache->DeAllocate(ptr, size);
}