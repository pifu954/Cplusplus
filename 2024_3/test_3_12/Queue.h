#pragma once


// 命名空间——命名空间域，只影响使用，不影响生命周期
namespace A
{
	struct Node
	{
		struct Node* next;
		int val;
	};

	struct Queue
	{
		struct Node* head;
		struct Node* tail;
	};

	int min = 0;

	void QueueInit(struct Node* node);

	void QueuePush(struct Node* node, int x);
}


// 可嵌套使用
//namespace A
//{
//	namespace Y
//	{
//		struct Node
//		{
//			struct Node* next;
//			int val;
//		};
//
//		struct Queue
//		{
//			struct Node* head;
//			struct Node* tail;
//		};
//
//		int min = 0;
//	}
//}
