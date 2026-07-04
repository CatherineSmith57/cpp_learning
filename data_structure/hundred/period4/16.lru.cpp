/*实现LRU缓存
一、问题描述
设计和实现一个LRU（最近最少使用）缓存机制。

要求：

使用哈希表+双向链表实现

支持get和put操作

get：获取key对应的value，如果不存在返回-1

put：插入或更新key-value，如果容量满则淘汰最久未使用的

二、输入形式
第一行输入一个正整数capacity（1 ≤ capacity ≤ 1000），表示缓存容量。
第二行输入一个正整数m（1 ≤ m ≤ 10000），表示操作数量。
接下来m行，每行一个操作：

GET key：获取key的值

PUT key value：插入或更新key-value

三、输出形式
对于每个GET操作，输出对应的值或-1。

四、样例输入

2
6
PUT 1 1
PUT 2 2
GET 1
PUT 3 3
GET 2
GET 3
五、样例输出

1
-1
3
六、样例说明
操作过程：

PUT 1 1：缓存{1=1}

PUT 2 2：缓存{1=1, 2=2}

GET 1：返回1，1变为最近使用

PUT 3 3：容量满，淘汰2，缓存{1=1, 3=3}

GET 2：2不存在，返回-1

GET 3：返回3

七、评分标准
共10个测试用例。

八、类库使用要求
必须使用哈希表+双向链表实现。可以使用unordered_map和手动实现双向链表。*/

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

struct Node {
    int key;
    int value;
    Node* prev;
    Node* next;

    Node(int k = 0, int v = 0) : key(k), value(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
private:
    int capacity;
    unordered_map<int, Node*> cache;
    Node* head;
    Node* tail;

    void removeNode(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void addToFront(Node* node) {
        node->next = head->next;
        node->prev = head;
        head->next->prev = node;
        head->next = node;
    }

    void moveToFront(Node* node) {
        removeNode(node);
        addToFront(node);
    }

    Node* removeLeastRecentlyUsed() {
        Node* node = tail->prev;
        removeNode(node);
        return node;
    }

public:
    LRUCache(int cap) : capacity(cap) {
        head = new Node();
        tail = new Node();
        head->next = tail;
        tail->prev = head;
    }

    ~LRUCache() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* nextNode = cur->next;
            delete cur;
            cur = nextNode;
        }
    }

    int get(int key) {
        if (!cache.count(key)) {
            return -1;
        }

        Node* node = cache[key];
        moveToFront(node);
        return node->value;
    }

    void put(int key, int value) {
        if (cache.count(key)) {
            Node* node = cache[key];
            node->value = value;
            moveToFront(node);
            return;
        }

        if (static_cast<int>(cache.size()) == capacity) {
            Node* removed = removeLeastRecentlyUsed();
            cache.erase(removed->key);
            delete removed;
        }

        Node* node = new Node(key, value);
        addToFront(node);
        cache[key] = node;
    }
};

int main() {
    int capacity, m;
    cin >> capacity >> m;

    LRUCache cache(capacity);
    string op;

    for (int i = 0; i < m; ++i) {
        cin >> op;
        if (op == "GET") {
            int key;
            cin >> key;
            cout << cache.get(key) << "\n";
        } else {
            int key, value;
            cin >> key >> value;
            cache.put(key, value);
        }
    }

    return 0;
}
