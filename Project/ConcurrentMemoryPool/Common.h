#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <map>
#include <time.h>
#include <assert.h>
#include <thread>
#include <mutex>
#include <cstdint>
#include <new>
#include <cstring>
#ifndef _WIN32
#include <sys/mman.h>
#include <unistd.h>
#endif

using std::cout;
using std::endl;

static const int MAX_BYTES = 256 * 1024;
static const int NFREELISTS = 208;
static const int NPAGES = 129;
static const int PAGE_SHIFT = 13;
typedef size_t PAGE_ID;

static const size_t PAGE_SIZE = static_cast<size_t>(1) << PAGE_SHIFT;

#ifdef _WIN32
	#include <windows.h>
#else
	// Linux...
#endif

// 直接去堆上按页申请空间
inline static void* SystemAlloc(size_t kpage)
{
	size_t bytes = kpage << PAGE_SHIFT;
	void* ptr = nullptr;
#ifdef _WIN32
	void* ptr = VirtualAlloc(nullptr, kpage << 13,
		MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
#else
	void* base = mmap(nullptr, bytes + PAGE_SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if(base == MAP_FAILED)
		ptr = nullptr;
	else
	{
		uintptr_t raw = reinterpret_cast<uintptr_t>(base);
		uintptr_t aligned = (raw + PAGE_SIZE - 1) & ~(PAGE_SIZE -1);
		size_t head = static_cast<size_t>(aligned - raw);
		size_t tail = bytes + PAGE_SIZE - head - bytes;
		if(head)
			munmap(base, head);
		if(tail)
			munmap(reinterpret_cast<void*>(aligned + bytes), tail);
		ptr = reinterpret_cast<void*>(aligned);
	}
#endif	
	if (ptr == nullptr)
		throw std::bad_alloc();
	return ptr;
}

inline static void SystemFree(void* ptr, [[maybe_unused]] size_t kpage)
{
#ifdef _WIN32
	VirtualFree(ptr, 0, MEM_RELEASE);
#else
	munmap(ptr, kpage << PAGE_SHIFT);
#endif
}

// 取出节点首部一个指针的大小
static void*& NextObj(void* obj)
{
	return *(void**)obj;
}

// 管理小对象的自由链表
class FreeList
{
public:
	void Push(void* obj)
	{
		assert(obj);

		// 头插
		NextObj(obj) = _freelist;
		_freelist = obj;
		++_size;
	}

	void Push(void* start, void* end, size_t n)
	{
		NextObj(end) = _freelist;
		_freelist = start;

		_size += n;
	}

	void* Pop()
	{
		assert(_freelist);

		// 头删
		void* obj = _freelist;
		_freelist = NextObj(obj);
		--_size;

		return obj;
	}

	void Pop(void*& start, void* end, size_t n)
	{
		assert(n <= _size);
		start = _freelist;
		end = start;

		for (size_t i = 0; i < n - 1; ++i)
		{
			end = NextObj(end);
		}

		_freelist = NextObj(end);
		NextObj(end) = nullptr;
		_size -= n;
	}

	bool Empty()
	{
		return _freelist == nullptr;
	}

	size_t& MaxSize()
	{
		return _maxSize;
	}

	size_t Size()
	{
		return _size;
	}

private:
	void* _freelist = nullptr;	// 自由链表头节点
	size_t _maxSize = 1;		// thread cache一次性最多向 central cache申请多少内存对象
	size_t _size = 0;			// 自由链表中挂有多少内存对象
};

// 管理对齐和映射等关系
class SizeClass
{
public:
	/* 整体控制在最多10%左右的内碎片浪费
	 [1,128]				8byte对齐		freelist[0,16)
	 [128+1,1024]			16byte对齐		freelist[16,72)
	 [1024+1,8*1024]		128byte对齐		freelist[72,128)
	 [8*1024+1,64*1024]		1024byte对齐	freelist[128,184)
	 [64*1024+1,256*1024]	8*1024byte对齐	freelist[184,208)*/

	//static size_t _RoundUp(size_t bytes, size_t alignNum)
	//{
	//	size_t alignSize = 0;
	//	if (bytes % alignNum != 0)
	//	{
	//		alignSize = (bytes / alignNum + 1) * alignNum;
	//	}
	//	else
	//	{
	//		alignSize = bytes;
	//	}
	//	return alignSize;
	//}

	static inline size_t _AlignUp(size_t bytes, size_t alignNum)
	{
		return ((bytes + alignNum - 1) & ~(alignNum - 1));
	}

	// 计算分配空间大小
	static inline size_t AlignUp(size_t bytes)
	{
		if(bytes <= 128)
		{ 
			return _AlignUp(bytes, 8);
		}
		else if(bytes <= 1024)
		{
			return _AlignUp(bytes, 16);
		}
		else if(bytes <= 8 * 1024)
		{
			return _AlignUp(bytes, 128);
		}
		else if(bytes <= 64 * 1024)
		{ 
			return _AlignUp(bytes, 1024);
		}
		else if(bytes <= 256 * 1024)
		{ 
			return _AlignUp(bytes, 8 * 1024);
		}
		else
		{
			return _AlignUp(bytes, 1 << PAGE_SHIFT);
		}
	}

	/*size_t _Index(size_t bytes, size_t alignNum)
	{
		if (bytes % alignNum == 0)
		{
			return bytes / alignNum - 1;
		}
		else
		{
			return bytes / alignNum;
		}
	}*/

	static inline size_t _Index(size_t bytes, size_t align_shift)
	{
		return ((bytes + (static_cast<unsigned long long>(1) << align_shift) - 1) >> align_shift) - 1;
	}

	// 计算映射的哪一个自由链表桶
	static inline size_t Index(size_t bytes)
	{
		assert(bytes <= MAX_BYTES);
		// 每个区间有多少个自由链表
		static int group_array[4] = { 16, 56, 56, 56 };
		if (bytes <= 128) {
			return _Index(bytes, 3);
		}
		else if (bytes <= 1024) {
			return _Index(bytes - 128, 4) + group_array[0];
		}
		else if (bytes <= 8 * 1024) {
			return _Index(bytes - 1024, 7) + group_array[1] + group_array[0];
		}
		else if (bytes <= 64 * 1024) {
			return _Index(bytes - 8 * 1024, 10) + group_array[2] + group_array[1]
				+ group_array[0];
		}
		else if (bytes <= 256 * 1024) {
			return _Index(bytes - 64 * 1024, 13) + group_array[3] +
				group_array[2] + group_array[1] + group_array[0];
		}
		else {
			assert(false);
		}
		return 0;
	}

	static size_t NumMoveSize(size_t size)
	{
		assert(size > 0);
		// [2, 512]，一次批量移动多少个对象的(慢启动)上限值
		// 小对象一次批量上限高
		// 大对象一次批量上限低
		size_t num = MAX_BYTES / size;
		if (num < 2)
			num = 2;
		if (num > 512)
			num = 512;
		return num;
	}

	// 计算一次申请多少页
	static size_t NumMovePage(size_t size)
	{
		size_t num = NumMoveSize(size);
		size_t npage = num * size;

		npage >>= PAGE_SHIFT;
		if (npage == 0)
			npage = 1;
		return npage;
	}
};

struct Span
{
	PAGE_ID _pageId = 0;		// 大块内存起始页号
	size_t _n = 0;				// 页的数量

	Span* _prev = nullptr;		// 双向链表结构
	Span* _next = nullptr;

	size_t _objSize = 0;		// 切成的小块对象的大小
	size_t _useCount = 0;		// 切成的小内存块，被分配给thread cache的数量
	void* _freeList = nullptr;	// 管理切好的小内存块的自由链表

	bool _isUse = false;		// 是否在被使用
};

class spanList
{
public:
	spanList()
	{
		_head = new Span;
		_head->_prev = _head;
		_head->_next = _head;
	}

	Span* Begin()
	{
		return _head->_next;
	}

	Span* End()
	{
		return _head;
	}

	void PushFront(Span* span)
	{
		Insert(Begin(), span);
	}

	Span* PopFront()
	{
		Span* front = _head->_next;
		Erase(front);
		return front;
	}

	void Insert(Span* pos, Span* newSpan)
	{
		assert(pos);
		assert(newSpan);

		Span* prev = pos->_prev;
		prev->_next = newSpan;
		newSpan->_prev = prev;
		pos->_prev = newSpan;
		newSpan->_next = pos;
	}

	void Erase(Span* pos)
	{
		assert(pos);
		assert(pos != _head);

		Span* prev = pos->_prev, *next = pos->_next;
		prev->_next = next;
		next->_prev = prev;
	}

	bool Empty()
	{
		return _head->_next == _head;
	}

private:
	Span* _head;
public:
	std::mutex _mtx; // 桶锁
};
