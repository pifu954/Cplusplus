#include "ObjectPool.hpp"
#include "Common.h"
#include "ConcurrentAlloc.h"

//struct TreeNode
//{
//	int _val;
//	TreeNode* _left;
//	TreeNode* _right;
//	TreeNode()
//		:_val(0)
//		, _left(nullptr)
//		, _right(nullptr)
//	{}
//};
//
//void TestObjectPool()
//{
//	// 申请释放的轮次
//	const size_t Rounds = 5;
//	// 每轮申请释放多少次
//	const size_t N = 1000000;
//	size_t begin1 = clock();
//	std::vector<TreeNode*> v1;
//	v1.reserve(N);
//	for (size_t j = 0; j < Rounds; ++j)
//	{
//		for (int i = 0; i < N; ++i)
//		{
//			v1.push_back(new TreeNode);
//		}
//		for (int i = 0; i < N; ++i)
//		{
//			delete v1[i];
//		}
//		v1.clear();
//	}
//	size_t end1 = clock();
//	ObjectPool<TreeNode> TNPool;
//	size_t begin2 = clock();
//	std::vector<TreeNode*> v2;
//	v2.reserve(N);
//	for (size_t j = 0; j < Rounds; ++j)
//	{
//		for (int i = 0; i < N; ++i)
//		{
//			v2.push_back(TNPool.New());
//		}
//		for (int i = 0; i < 100000; ++i)
//		{
//			TNPool.Delete(v2[i]);
//		}
//		v2.clear();
//	}
//	size_t end2 = clock();
//	cout << "new cost time:" << end1 - begin1 << endl;
//	cout << "object pool cost time:" << end2 - begin2 << endl;
//}

void Alloc1()
{
	for (int i = 0; i < 5; i++)
	{
		void* ptr = ConcurrentAlloc(10);
	}
}

void Alloc2()
{
	for (int i = 0; i < 6; i++)
	{
		void* ptr = ConcurrentAlloc(249);
	}
}

void TestTLS()
{
	std::thread t1(Alloc1);
	t1.join();
	std::thread t2(Alloc2);
	t2.join();
}

void TestConcurrentAlloc1()
{
	void* p1 = ConcurrentAlloc(8);
	void* p2 = ConcurrentAlloc(100);
}

void TestConcurrentAlloc2()
{
	for (int i = 0; i < 1024; i++)
	{
		void* p = ConcurrentAlloc(6);
		cout << p << endl;
	}

	void* p = ConcurrentAlloc(6);
	cout << p << endl;
}

void TestConcurrentFree()
{
	void* p1 = ConcurrentAlloc(8);
	void* p2 = ConcurrentAlloc(1);
	void* p3 = ConcurrentAlloc(6);
	void* p4 = ConcurrentAlloc(2);
	void* p5 = ConcurrentAlloc(5);
	void* p6 = ConcurrentAlloc(5);
	void* p7 = ConcurrentAlloc(5);

	ConcurrentFree(p1);
	ConcurrentFree(p2);
	ConcurrentFree(p3);
	ConcurrentFree(p4);
	ConcurrentFree(p5);
	ConcurrentFree(p6);
	ConcurrentFree(p7);
}

void BigTest()
{
	void* p1 = ConcurrentAlloc(257 * 1024);
	ConcurrentFree(p1);
	void* p2 = ConcurrentAlloc(129 * 8 * 1024);
	ConcurrentFree(p2);
}

//int main()
//{
//	//TestObjectPool();
//	//TestTLS();
//	//TestConcurrentAlloc2();
//	TestConcurrentFree();
//	BigTest();
//
//	return 0;
//}