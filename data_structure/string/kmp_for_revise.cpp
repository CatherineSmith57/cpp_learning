// 自己写的 count for t appearing times 

#include <iostream> 
using namespace std;

int Next[100];
void getNext(string t){
    Next[0] = -1;
    int j = 0;
    int k = -1;
    int len = t.length();
    while (j < len)
    {
        if (k == -1 || t[k] == t[j])
        {
            j++;
            k++;
            Next[j] = k;
        }
        else k = Next[k];
    }
    
}

void cnt_kmp(const string& s,const string &t){
    int cnt = 0;
    int lens = s.length(), lent = t.length();
    int i = 0 , j = 0;
    while (i < lens && j < lent)
    {
        if (j == -1 || s[i] == t[j])
        {
            i++;
            j++;
        }
        else j = Next[j];
        if (j == lent)      // j 在最后一次匹配完之后会++；所以j就等于== lent
        {
            cnt++;
            j = Next[j];
        }
        
    }
    cout << cnt;
}

int main(){
    string s,t;
    cin >> s;
    cin >> t;
    getNext(t);
    cnt_kmp(s,t);
    return 0;
}