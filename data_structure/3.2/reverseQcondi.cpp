//核心算法逻辑错误（没有真正使用栈的特性）

#include <iostream>
using namespace std;
int main(){
    int stc[99999];
    int qu[99999];
    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> qu[i];
    }
    for (int i = 0; i < n; i++)
    {
        stc[i] = qu[i];
    }
    int j = 0;
    for (int i = n-1;i >= 0 ;i--)
    {
        if (stc[i] != -1)
        {
            if (qu[j] != -1)
            {
                qu[j] = stc[i];
                j++;
            }
            else{
                qu[++j] = stc[i];
                ++j;
            }
        }
        
    }
    for (int i = 0; i < n; i++)
    {
        cout << qu[i] << " ";
    }
    
}