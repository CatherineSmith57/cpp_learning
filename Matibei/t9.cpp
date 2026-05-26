#include <iostream>
#include  <string>
#define NUM 1000000007  //10 + 7
using namespace std;

int main(){
    long long n,q;
    cin >> n >> q;
    for (long long i = 0; i < q; i++)
    {
        long long l,r;
        cin >> l >> r;
        long long sum = 0;
        for (long long j = l; j <= r; j++)
        {
            long long avr = n/j;
            long long mod = avr % j;
            sum += mod;
        }
        cout << sum << endl;
    }
    
}