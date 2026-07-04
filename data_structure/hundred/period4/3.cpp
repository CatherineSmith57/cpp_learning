/*3. 归并排序
归并排序-非递归
一、问题描述
给定一个整数数组，使用归并排序算法（非递归/迭代实现）将其按升序排列，输出排序后的数组。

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

void mergeSortIterative(vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    vector<int> temp(n);

    for (int len = 1; len < n; len *= 2) {
        for (int left = 0; left < n; left += len * 2) {
            int mid = left + len - 1;
            if (mid >= n - 1) {
                continue;
            }

            int right = left + len * 2 - 1;
            if (right >= n) {
                right = n - 1;
            }

            mergeRange(nums, temp, left, mid, right);
        }
    }
}

int main() {
    int n;
    cin >> n;

    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    mergeSortIterative(nums);

    for (int i = 0; i < n; ++i) {
        if (i > 0) {
            cout << " ";
        }
        cout << nums[i];
    }

    return 0;
}
