#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <stack>
using namespace std;

int Next[100];  //next[j] 表示失配时j跳到的下一个位置
void getNext(string t){
    Next[0] = -1;
    int j = 0;
    int k = -1;
    int len = t.length();
    while (j < len)
    {
        if (k == -1 || t[j] == t[k]) // 判断就是 已经匹配好的
        {
            j++;
            k++;        //    更新 j，k, 位置
            Next[j] = k;        // 子串的公共前后
        }
        else k = Next[k];   //失配 → j = Next[j]，模式串跳到合适位置，主串 i 不回退
    }
    
}

int main(){
    ifstream fin("in.txt");
    string s ,t;
    getline(fin,s);
    getline(fin,t);
    if (t == "")
    {
        cout << 0;
        return 1;
    }
    
    getNext(t);
    int i = 0;
    int j = 0;
    int m = s.length(), n = t.length();
    while (i < m && j < n)
    {
        if (j == -1 || s[i] == t[j])        //j == -1 要从头比对，i 、 j都要++
        {
            i++;
            j++;
        }
        else{
            j = Next[j];            //失配则j回退，i不退
        }
    }
    if (j == n)
    {
        cout << i - j;
    }
    else cout << -1;
    return 0;
}