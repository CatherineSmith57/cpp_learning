#include <iostream>
using namespace std;

long long cow_num[99999] = {0,1,2,3};

long long cow(int n){

    if (n >= 4)
    {
        if (!cow_num[n-1])
        {
            cow_num[n-1] = cow(n-1);
        }
        if (!cow_num[n-3])
        {
            cow_num[n-3] = cow(n-3);
        }
        cow_num[n] = cow_num[n-1] + cow_num[n-3];
        return cow_num[n];
    }
    else return cow_num[n];
}

int main(){
    int n;
    while (cin >> n && n)
    {
        cout << cow(n) << endl;
    }
    
}
