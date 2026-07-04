/*4. 基数排序
一、问题描述
给定一个非负整数数组，使用基数排序算法将其按升序排列，输出排序后的数组。

二、输入形式
第一行输入一个正整数n（1 ≤ n ≤ 100000），表示数组长度。
第二行输入n个整数，表示数组元素（0 ≤ 元素 ≤ 10^9）。

三、输出形式
输出排序后的数组，元素用空格分隔。

四、样例输入

8
170 45 75 90 802 24 2 66
五、样例输出

2 24 45 66 75 90 170 802
六、评分标准
共10个测试用例。

七、类库使用要求
可以使用vector、queue。*/

#include <iostream> 
#include <vector>
#include <queue>
using namespace std;


int getbit(int num,int mi){
    int i = 1;
    while (i < mi)
    {
        num /= 10;
        i++;
    }
    num %= 10;
    return num;
}

void baseSort( vector<int> &list,int cnt){
    int n = list.size();
    vector<queue<int>> asist(10);
    
    for (int i = 1; i <= cnt; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int bit = getbit(list[j], i);
            asist[bit].push(list[j]);
        }
        list.clear();
        for (int j = 0; j <= 9; j++)
        {
            while (!asist[j].empty())
            {

                list.push_back(asist[j].front());
                asist[j].pop();
            }
            
            
        }
    }
    
}

void printvec(vector<int>& path){
    for (int i : path)
    {
        cout << i  << " ";
    }
    //cout << "\n";
    
}

int main(){
    int n;
    cin >> n;
    vector<int> list(n);
    int maxv = 0;
    for (int i = 0; i < n; i++)
    {
        cin >> list[i];
        if (list[i] > maxv)
        {
            maxv = list[i];
        }
        
    }
    int cnt = 0;
    while (maxv > 0)
    {
        cnt++;
        maxv /= 10;
    }
    
    baseSort(list,cnt);
    printvec(list);
}
