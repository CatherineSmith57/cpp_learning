#include <iostream>
#include <string>
using namespace std;
int main(){
    int n;
    cin >> n;
    cin.ignore();
    string qu,stk;
    getline(cin,qu);
    int len = qu.length();
    int j = 0;
    for (int i = 0; i < len; i++)
    {
        if (qu[i] != ' ')
        {
            stk[j] = qu[i];
            j++;
        }
        
    }
    j--;
    for (int i = 0; i < len; i++)
    {
        if (qu[i] != ' ')
        {
            qu[i] = stk[j];
            j--;
        }
        
    }
    cout <<  qu;
}