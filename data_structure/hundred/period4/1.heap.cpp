/*1. 堆排序
堆排序
一、问题描述
给定一个整数数组，使用堆排序算法将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素。

三、输出形式
输出排序后的数组，元素用空格分隔。

四、样例输入

8
5 2 8 1 9 3 7 4
五、样例输出

1 2 3 4 5 7 8 9
六、评分标准
共10个测试用例。

七、类库使用要求
可以使用vector。禁止使用STL堆和排序函数。必须手动实现堆*/

#include <iostream>
#include <vector>
using namespace std;

void siftDown(vector<int>& nums, int start, int heapSize) {
    int parent = start;

    while (true) {
        int left = parent * 2 + 1;
        int right = left + 1;
        int largest = parent;

        if (left < heapSize && nums[left] > nums[largest]) {
            largest = left;
        }
        if (right < heapSize && nums[right] > nums[largest]) {
            largest = right;
        }

        if (largest == parent) {
            break;
        }

        swap(nums[parent], nums[largest]);
        parent = largest;
    }
}

void heapSort(vector<int>& nums) {
    int n = static_cast<int>(nums.size());

    for (int i = n / 2 - 1; i >= 0; --i) {
        siftDown(nums, i, n);
    }

    for (int end = n - 1; end > 0; --end) {
        swap(nums[0], nums[end]);
        siftDown(nums, 0, end);
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    heapSort(nums);

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }

    return 0;
}
