#include <iostream>
using namespace std;
int Fabonacci(int a);
int main(){
    int n;
    cin >> n;
    cout << Fabonacci(n);
    return 0;   
}
int Fabonacci(int a)
{
    if(a == 1) return 1;
    else if(a == 2) return 1;
    else return Fabonacci(a - 1) + Fabonacci(a - 2);
}