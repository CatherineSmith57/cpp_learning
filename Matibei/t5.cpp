#include <iostream>
#include  <string>
using namespace std;

int main(){
    int n,d;
    cin >> n >> d;
    int x1 = 0,x2 = 0;
    long long sum = 0;

    //long long base1 = n/d;
    for (int i = d; i <= n; i++)
    {
        sum += n/d;
    }
    
    sum *= 2;                   // 1 row *2
    sum *= 2;
    sum += 2*n/(d-1);

    
     
    cout << sum;
}