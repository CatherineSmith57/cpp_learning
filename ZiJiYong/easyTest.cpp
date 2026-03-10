#include <iostream>
using namespace std;
int main(){
    int a,b,c,d;
    cin >> a >> b >> c >> d;
    int m = d + 60 - b;
    int x = m / 60;
    m %= 60;
    int h = c - a - 1 + x;
    cout << h << " " << m ;
}