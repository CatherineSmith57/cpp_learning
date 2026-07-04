/*2. 归并排序-递归
归并排序-递归
一、问题描述
给定一个整数数组，使用归并排序算法（递归实现）将其按升序排列，输出排序后的数组。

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
可以使用vector。禁止使用STL排序函数。*/

#include <iostream>
#include <vector>
using namespace std;

void mergeRange(vector<int>& nums, vector<int>& temp, int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (nums[i] <= nums[j]) {
            temp[k++] = nums[i++];
        } else {
            temp[k++] = nums[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = nums[i++];
    }

    while (j <= right) {
        temp[k++] = nums[j++];
    }

    for (int p = left; p <= right; ++p) {
        nums[p] = temp[p];
    }
}

void mergeSort(vector<int>& nums, vector<int>& temp, int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSort(nums, temp, left, mid);
    mergeSort(nums, temp, mid + 1, right);      //分
    mergeRange(nums, temp, left, mid, right);       //合
}

int main() {
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    vector<int> temp(n);
    mergeSort(nums, temp, 0, n - 1);

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }

    return 0;
}
