//dfs TE 26.03.04
//around 20min
//ac 2026.3.6

#include <iostream>
using namespace std;

int cnt = 1;

void isVSeries(int n){
    if(n == 0) return;
    int x = n/2;
    cnt += x;
    for (int i = x; i >= 1; i--)
    {
        isVSeries(i);
    }
}

int main(){
    int n;
    cin >> n;
    //isVSeries(n);
    // f(i)= f(i/2)
    int f[1001] = {0};
    f[1] = 1;
    for (int i = 2; i <= n;++i)
    {
        for (int j = 1; j <= i/2; ++j)
        {
            f[i] += f[j];
        }
        f[i]++;
    }

    cout << f[n];
}