#pragma once

#include "Common.h"

class ThreadCache
{
public:
	// 申请和释放内存空间
	void* Allocate(size_t size);
	void DeAllocate(void* ptr, size_t size);
	// 从中心缓存获取对象
	void* FetchFromCentralCache(size_t index, size_t size);

private:
	FreeList _freeLists[NFREELISTS];
};

static _declspec(thread) ThreadCache* TLS_ThreadCache = nullptr;