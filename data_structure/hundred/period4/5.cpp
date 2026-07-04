/*一、问题描述
给定一个非负整数数组，使用计数排序算法将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素（0 ≤ 元素 ≤ 1000）。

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
可以使用vector。*/

#include <iostream>
#include <vector>
#define MAXN 100001
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> box;
    box.resize(MAXN,0);
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        box[x]++;
    }
    for (int i = 0; i < MAXN; i++)
    {
        while(box[i] > 0)
        {
            cout << i << " ";
            box[i]--;
        }
        
    }
    
}