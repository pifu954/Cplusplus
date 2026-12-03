#include <cstdio>
#include <vector>
#include "ConcurrentAlloc.h"

static void Round(const char* name, bool reverse)
{
	std::vector<void*> v;
	v.reserve(256);
	for (int i = 0; i < 256; ++i)
		v.push_back(ConcurrentAlloc(300 * 1024));

	// 释放前先碰一遍：如果 span 被错误合并，这里会读到已被复用的内存
	for (void* p : v) { *(volatile char*)p = 1; (void)*(volatile char*)p; }

	for (int i = 0; i < 256; ++i)
		ConcurrentFree(v[reverse ? 255 - i : i]);

	std::printf("%s: ok\n", name);
}

int main()
{
	std::setvbuf(stdout, nullptr, _IONBF, 0);
#if defined(_WIN32)
	SetConsoleOutputCP(CP_UTF8);
#endif
	Round("forward", false);
	Round("reverse", true);
	std::printf("test_bigspan passed\n");
	return 0;
}