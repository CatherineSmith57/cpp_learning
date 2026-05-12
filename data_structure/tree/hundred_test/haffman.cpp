#include <iostream>
#include <queue>
using namespace std;

int main(){
    priority_queue<int, vector<int>, greater<int>> ht;
    //priority_queue<int> ht; == priority_queue<int, vector<int>, less<int>> ht;
    int n;
    cin >> n;
    for (size_t i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        ht.push(x);
    }
    int sum = 0;
    while (ht.size() > 1)
    {
        int x1,x2;
        x1 = ht.top(); ht.pop();
        x2 = ht.top(); ht.pop();
        x1 += x2;
        sum += x1;
        ht.push(x1);
    }
    
    cout << sum;
    
}