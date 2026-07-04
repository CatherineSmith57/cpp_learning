/*17. 实现LFU缓存
实现LFU缓存
一、问题描述
设计和实现一个LFU（最不经常使用）缓存机制。

要求：

当缓存满时，淘汰访问次数最少的key；访问次数相同时，淘汰最久未使用的

支持get和put操作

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

PUT 1 1：缓存{1=1}，访问次数1:1次

PUT 2 2：缓存{1=1, 2=2}，访问次数1:各1次

GET 1：返回1，访问次数1:2次，2:1次

PUT 3 3：容量满，2访问次数最少，淘汰2，缓存{1=1, 3=3}

GET 2：2不存在，返回-1

GET 3：返回3

七、评分标准
共10个测试用例。

八、类库使用要求
可以使用unordered_map、list、set。*/

#include <iostream>
#include <list>
#include <string>
#include <unordered_map>
using namespace std;

struct LFUNode {
    int value;
    int freq;
    list<int>::iterator it;
};

class LFUCache {
private:
    int capacity;
    int minFreq;
    unordered_map<int, LFUNode> nodes;
    unordered_map<int, list<int>> freqKeys;

    void touch(int key) {
        int freq = nodes[key].freq;
        freqKeys[freq].erase(nodes[key].it);

        if (freqKeys[freq].empty()) {
            freqKeys.erase(freq);
            if (minFreq == freq) {
                ++minFreq;
            }
        }

        ++nodes[key].freq;
        int newFreq = nodes[key].freq;
        freqKeys[newFreq].push_front(key);
        nodes[key].it = freqKeys[newFreq].begin();
    }

public:
    LFUCache(int cap) : capacity(cap), minFreq(0) {}

    int get(int key) {
        if (!nodes.count(key)) {
            return -1;
        }

        int value = nodes[key].value;
        touch(key);
        return value;
    }

    void put(int key, int value) {
        if (capacity == 0) {
            return;
        }

        if (nodes.count(key)) {
            nodes[key].value = value;
            touch(key);
            return;
        }

        if (static_cast<int>(nodes.size()) == capacity) {
            int oldKey = freqKeys[minFreq].back();
            freqKeys[minFreq].pop_back();
            if (freqKeys[minFreq].empty()) {
                freqKeys.erase(minFreq);
            }
            nodes.erase(oldKey);
        }

        minFreq = 1;
        freqKeys[1].push_front(key);
        nodes[key] = {value, 1, freqKeys[1].begin()};
    }
};

int main() {
    int capacity, m;
    cin >> capacity >> m;

    LFUCache cache(capacity);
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
