#include <iostream>
#include <vector>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    int tg;
    cin >> tg;
    vector<int> path;
    int left = 0 , right = n-1;
    int mid = left + (right - left) / 2;
    bool is_found = 0;
    while (left <= right)
    {
        path.push_back(a[mid]);
        if (tg < a[mid])
        {
            right = mid - 1;
        }
        else if (tg > a[mid])
        {
            left = mid + 1;
        }
        else if (tg == a[mid]){
            is_found = 1;
            break;
        }
        else{
            break;
        }
        mid = left + (right - left) / 2;
    }
   // cout << is_found;
    if (!is_found)
    {
        cout << "Not Found";
        return 0;
    }
    int x = 1;
    for (int i : path)
    {
        if(!x) cout << " ";
        cout << i ;
        x = 0;
    }
    
}