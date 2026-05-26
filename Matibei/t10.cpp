#include <iostream>
#include  <string>

using namespace std;
int main(){
    int n;
    int a[10001];
    long long avr;
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        avr += a[i];
    }
    avr /= n;
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] > avr)
        {
            sum++;
        }
        
    }
    cout << sum;
}