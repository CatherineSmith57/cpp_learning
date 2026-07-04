/*8. 数组中第k大的元素-快速选择
数组中第k大的元素-快速选择
一、问题描述
给定一个整数数组和一个整数k，使用快速选择算法（Quick Select）找出数组中第k大的元素。

二、输入形式
第一行输入两个正整数n和k（1 ≤ k ≤ n ≤ 100000），表示数组长度和k值。
第二行输入n个整数，表示数组元素。

三、输出形式
输出第k大的元素。

四、样例输入

6 2
3 2 1 5 6 4
五、样例输出

5
六、评分标准
共10个测试用例。

七、类库使用要求
可以使用vector。使用快速选择算法，平均O(n)时间复杂度。*/

#include <iostream>
#include <vector>
using namespace std;

int partitionDesc(vector<int>& nums, int left, int right) {
    int pivot = nums[right];
    int i = left;

    for (int j = left; j < right; ++j) {
        if (nums[j] > pivot) {
            swap(nums[i], nums[j]);
            ++i;
        }
    }

    swap(nums[i], nums[right]);
    return i;
}

int quickSelect(vector<int>& nums, int left, int right, int targetIndex) {
    if (left == right) {
        return nums[left];
    }

    int pivotIndex = partitionDesc(nums, left, right);

    if (pivotIndex == targetIndex) {
        return nums[pivotIndex];
    }
    if (pivotIndex > targetIndex) {
        return quickSelect(nums, left, pivotIndex - 1, targetIndex);
    }
    return quickSelect(nums, pivotIndex + 1, right, targetIndex);
}

int main() {
    int n, k;
    cin >> n >> k;

    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    cout << quickSelect(nums, 0, n - 1, k - 1);
    return 0;
}
