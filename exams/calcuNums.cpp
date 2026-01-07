#include <iostream>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

int main() {
    // 1. 读取输入的整数个数和整数列表
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; ++i) {
        cin >> nums[i];
    }

    // 2. 统计每个整数的出现次数（map默认按key升序，方便后续处理）
    map<int, int> countMap; // map<key,value>
    for (int num : nums) {
        countMap[num]++; // num is a key
    }

    // 3. 找到最大的出现次数
    int maxCount = 0;
    for (auto& pair : countMap) {
        if (pair.second > maxCount) {
            maxCount = pair.second;
        }
    }

    // 4. 输出出现次数等于maxCount的整数（map已升序，直接遍历即可）
    for (auto& pair : countMap) {
        if (pair.second == maxCount) {
            cout << pair.first << " " << maxCount << endl;
        }
    }

    return 0;
}