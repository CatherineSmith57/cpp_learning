#include <iostream>
#include <stack>
using namespace std;

int main(){
    int n;
    cin >> n;
    stack<int> ms,hs;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        if (ms.empty() || num <= ms.top())
        {
            ms.push(num);
        }
        else{
            while (!ms.empty() && num > ms.top())
            {
                hs.push(ms.top());
                ms.pop();
            }
            ms.push(num);
            while (!hs.empty())
            {
                ms.push(hs.top());
                hs.pop();
            }
            
        }
    }
    while (!ms.empty())
    {
        cout << ms.top() << " ";
        ms.pop();
    }
    
}