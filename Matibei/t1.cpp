#include <iostream>
using namespace std;
int main(){
    int x;
    cin >> x;
    int y = 0;
    for (int i = 0; i < 3; i++)
    {
        int z = x % 10;
        y = y*10 + z;
        x /= 10;
    }
    cout << y;
}