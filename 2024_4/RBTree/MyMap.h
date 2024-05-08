#pragma once
#include "RBTree.h"

namespace ykh
{
	template<class K, class T>
	class map
	{
	public:
		struct MapKeyOfT
		{
			const K& operator()(const pair<K, T>& kv)
			{
				return kv.first;
			}
		};
		// 对类模板取内嵌类型，加typename告诉编译器这里是类型
		typedef typename RBTree<K, pair<const K, T>, MapKeyOfT>::iterator iterator;
		typedef typename RBTree<K, pair<const K, T>, MapKeyOfT>::const_iterator const_iterator;

		iterator begin()
		{
			return _t.begin();
		}

		iterator end()
		{
			return _t.end();
		}

		T& operator[](const K& key)
		{
			pair<iterator, bool> ret = insert(make_pair(key, T()));
			return ret.first->second;
		}

		pair<iterator, bool> insert(const pair<K, T>& kv)
		{
			return _t.Insert(kv);
		}

	private:
		RBTree<K, pair<const K, T>, MapKeyOfT> _t;
	};
}
