#include <iostream>
#include <queue>
#include <vector>
#include <sstream>
#include <string>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> arr;
    vector<int> judge(n);
    bool f = 0;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        arr.push_back(x);
        if (!f && x >= 0 && x == i)
        {
            cout << "Yes";
            f = 1;
        }
        
    }
    if (!f)
    {
         cout << "No";
    }
    
   
}