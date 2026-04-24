#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>
#include <sstream>
using namespace std;

int main(){
    int n,m;
    cin >> n >> m;
    vector<int> a,b,result;
    for (int i = 0; i < n; i++)
    {
        int num;
        cin >> num;
        a.push_back(num);
        
    }
    for (int i = 0; i < m; i++)
    {
        int num;
        cin >> num;
        b.push_back(num);
        
    }
    int i = 0;
    int j = 0;
    while (i < n && j < m)
    {
        if (a[i] < b[j])
        {
            result.push_back(a[i]);
            i++;
        }
        else{
            result.push_back(b[j]);
            j++;
        }
        
    }
    while (i < n)
    {
        result.push_back(a[i]);
        i++;
    }
    while (j < m)
    {
        result.push_back(b[j]);
        j++;
    }
    for (size_t k = 0; k < result.size(); k++)
    {
        cout << result[k] << " ";
    }
    
    
}