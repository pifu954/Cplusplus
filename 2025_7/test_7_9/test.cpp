#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;


struct Node
{
    int key, val;
    Node* prev, * next;
    Node() :key(0), val(0), prev(nullptr), next(nullptr) {}
    Node(int _key, int _val) :key(_key), val(_val), prev(nullptr), next(nullptr) {}
};

// 146. LRU »º´æ
class LRUCache
{
public:
    Node* head, * tail;
    unordered_map<int, Node*> hash;
    int capacity, size;

    LRUCache(int _capacity)
        :capacity(_capacity),
        size(0)
    {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    int get(int key)
    {
        if (!hash.count(key))
            return -1;

        int val = hash[key]->val;
        removeNode(hash[key]);
        Node* node = new Node(key, val);
        addNode(node);
        hash[key] = node;

        return val;
    }

    void put(int key, int value)
    {
        if (hash.count(key))
        {
            removeNode(hash[key]);
            Node* node = new Node(key, value);
            addNode(node);
            hash[key] = node;
        }
        else
        {
            if (capacity == size)
            {
                hash.erase(tail->prev->key);
                removeNode(tail->prev);
                --size;
            }
            Node* node = new Node(key, value);
            addNode(node);
            hash[key] = node;
            ++size;
        }
    }

    void removeNode(Node* node)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        delete node;
    }

    void addNode(Node* node)
    {
        node->prev = head;
        head->next->prev = node;
        node->next = head->next;
        head->next = node;
    }
};

int main()
{
    LRUCache* l = new LRUCache(2);
    l->put(2, 1);
    l->put(1, 1);
    cout << l->get(2) << endl;
    l->put(4, 1);
    cout << l->get(1) << endl;
    cout << l->get(2) << endl;

    return 0;
}