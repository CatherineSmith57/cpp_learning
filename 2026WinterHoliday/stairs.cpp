//  26.01.21 stairs problem
//  high-precision addition

#include <iostream>
using namespace std;
int main(){
    int N , K;
    long long method[100001] = {0}; //method : 0 -> i
    cin >> N >> K;
    method[0] = 1;
    for (int i = 1; i <= K; i++)
    {
        for (int j = 0; j < i; j++)  
        {
            method[i] += method[j];
            method[i] %= 100003;
        }
    }
    for (int i = K+1; i <= N; i++)
    {
        for (int j = i-K; j < i; j++)  
        {
            method[i] += method[j];
            method[i] %= 100003;
        } 
    }
    cout << method[N] % 100003;
}