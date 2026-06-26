#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

/*
【问题描述】
从标准输入中读入 n 个正整数元素（没有重复元素），构建大根堆，
输出大根堆序列；根据初始输入序列进行快速排序，输出第一趟快速排序
（以第一个数为分割数）后结果；根据这个结果进行冒泡排序，输出第一趟
冒泡结果。

【输入形式】
首先输入一个整数 n 表示元素个数，然后在第二行依次输入 n 个元素的值，
每个元素之间用空格分开。

【输出形式】
输出三行：
1. 第一行为大根堆序列
2. 第二行为快速排序第一次划分后结果
3. 第三行为第二行进行第一趟冒泡结果

【说明】
具体实现细节留给后续补充，这里先搭建完整框架。
*/

int n;
vector<int> a;  //原始输入

// ========== 输入 ==========
void readInput() {
    cin >> n;
    a.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
}

void printArray(const vector<int>& v) {
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << ' ';
        cout << v[i];
    }
    cout << '\n';
}

// ========== 大根堆 ==========
void siftDown(vector<int>& heap, int root, int end) {
    int parent = root;
    int child = parent * 2 + 1;  // 左孩子

    while (child < end) {
        // 先选出左右孩子中更大的那个
        if (child + 1 < end && heap[child + 1] > heap[child]) {
            ++child;
        }

        // 如果父结点已经不小于孩子，说明这棵子树满足大根堆
        if (heap[parent] >= heap[child]) {
            break;
        }

        swap(heap[parent], heap[child]);
        parent = child;
        child = parent * 2 + 1;
    }
}

vector<int> buildMaxHeap(const vector<int>& src) {
    vector<int> heap = src;
    // 从最后一个非叶子结点开始，依次下滤
    for (int i = (int)heap.size() / 2 - 1; i >= 0; --i) {
        siftDown(heap, i, (int)heap.size());
    }
    return heap;
}

// ========== 快速排序第一趟 ==========
vector<int> quickSortFirstPass(const vector<int>& src) {
    vector<int> res = src;
    int low = 0;
    int high = (int)res.size() - 1;
    int pivot = res[0];

    // 挖坑法：以第一个元素为分割数，做一趟划分
    while (low < high) {
        while (low < high && res[high] >= pivot) {
            --high;
        }
        res[low] = res[high];

        while (low < high && res[low] <= pivot) {
            ++low;
        }
        res[high] = res[low];
    }
    res[low] = pivot;

    return res;
}

// ========== 冒泡排序第一趟 ==========
vector<int> bubbleFirstPass(const vector<int>& src) {
    vector<int> res = src;
    // 按样例效果：从右往左做一趟，较小元素逐步冒到前面
    int len = res.size()-1;
    int len1 = len +1;
    // for (int i = 0; i < len; i++)
    // {
    //     if (res[i] > res[i+1])
    //     {
    //         swap(res[i],res[i+1]);
    //     }
        
    // }
    
    for (int j = len1; j > 0; --j) {
        if (res[j - 1] > res[j]) {
            swap(res[j - 1], res[j]);
        }
    }

    return res;
}

// ========== 主流程 ==========
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    readInput();

    vector<int> heapSeq = buildMaxHeap(a);
    vector<int> quickSeq = quickSortFirstPass(a);
    vector<int> bubbleSeq = bubbleFirstPass(quickSeq);

    printArray(heapSeq);
    printArray(quickSeq);
    printArray(bubbleSeq);

    return 0;
}
