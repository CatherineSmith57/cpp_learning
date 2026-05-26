#include <iostream>
#include  <string>
#define NUM 1000000007  //10 + 7
using namespace std;
int a[10002];

bool is_up(int start,int len){
    int s = start+1;
    int end = start+len-1;
    for (int i = s; i <= end; i++)
    {
        if (a[i] - a[i-1] <= 0)
        {
            return 0;
        }
        
    }
    return 1;
}

int main(){
    long long n,q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++)
    {
        cin >> a[i];
    }
    
    for (int i = 1; i <= q; i++)
    {
        int l,r;
        cin >> l >> r;
        bool f = 0;
        int maxlen = 0;
        for (int j = l; j <= r-2; j++)
        {
            for (int len = 3;len <= r-l+1;len++)
            {
                if (is_up(j,len) && len > maxlen)
                {
                    maxlen = len;
                }
            }
        }
        if (maxlen)
        {
            cout << "Yes" << endl;
        }
        else cout << "No" << endl;
    }
    
}