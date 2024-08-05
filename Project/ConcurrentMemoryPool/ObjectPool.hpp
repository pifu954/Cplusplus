#pragma once

#include <iostream>

using std::cout;
using std::endl;

#ifdef _WIN64
	#include <windows.h>
#else
	#include <unistd.h>
	#include <sys/mman.h>
#endif

// 直接去堆上按页申请空间
inline static void* systemAlloc(size_t kpage)
{
#ifdef _WIN64
	void* ptr = VirtualAlloc(nullptr, kpage * 8 * 1024,
		MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
#else
	void* ptr = sbrk(0);
	char* start = ptr;
	brk(start + kpage * 8 * 1024);
#endif
	if (ptr == nullptr)
		std::bad_alloc();
	return ptr;
}

template<class T>
class ObjectPool
{
public:
	ObjectPool()
		: _memory(nullptr)
		, _remainBytes(0)
		, _freeList(nullptr)
	{}

	T* New()
	{
		T* obj = nullptr;
		// 如果自由链表有对象，直接取一个
		if (_freeList)
		{
			obj = (T*)_freeList;
			_freeList = *((void**)_freeList);
		}
		else
		{
			if (_remainBytes < sizeof(T))
			{
				_remainBytes = 128 * 1024;
				//_memory = (char*)malloc(_remainBytes);
				_memory = (char*)systemAlloc(_remainBytes >> 13);
				if (_memory == nullptr)
					throw std::bad_alloc();
			}

			obj = (T*)_memory;
			size_t objsize = sizeof(T) < sizeof(void*) ? sizeof(void*) : sizeof(T);
			_memory += objsize;
			_remainBytes -= objsize;
		}

		// 显式使用定位new调用T的构造函数初始化
		new(obj)T;
		return obj;
	}

	void Delete(T* obj)
	{
		// 显式调用的T的析构函数进行清理
		obj->~T();
		// 头插到自由链表
		*((void**)obj) = _freeList;
		_freeList = obj;
	}

	~ObjectPool()
	{}

private:
	char* _memory;			// 指向申请的大块内存空间的指针
	size_t _remainBytes;	// 所申请大块内存空间的剩余字节数
	void* _freeList;		// 归还内存过程中链接的自由链表的头指针
};