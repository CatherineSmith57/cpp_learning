#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    map<int, int> count; // 键：整数，值：出现次数

    // 统计次数
    for (int i = 0; i < n; ++i) {
        int num;
        cin >> num;
        count[num]++;
    }

    // 找最大次数
    int max_freq = 0;
    for (auto& p : count) {
        if (p.second > max_freq) {
            max_freq = p.second;
        }
    }

    // 筛选并输出（map本身是升序的，直接遍历即可）
    for (auto& p : count) {
        if (p.second == max_freq) {
            cout << p.first << " " << max_freq << endl;
        }
    }

    return 0;
}