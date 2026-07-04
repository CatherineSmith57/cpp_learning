#include <iostream>
#include <vector>
using namespace std;
int n;

int left_edge(vector<int> &a,int tg){
    int left = 0 , right = n-1;
    int mid = left + (right - left) / 2;
    int edge = -1;
    while (left <= right)
    {
        if (tg < a[mid])
        {
            right = mid - 1;
        }
        else if (tg > a[mid])
        {
            left = mid + 1;
        }
        else if (tg == a[mid]){
            edge = mid;
            right = mid - 1;
            
        }
        else{
            break;
        }
        mid = left + (right - left) / 2;
    }
    return edge;
}

int right_edge(vector<int> &a,int tg){
    int left = 0 , right = n-1;
    int mid = left + (right - left) / 2;
    int edge = -1;
    while (left <= right)
    {
        if (tg < a[mid])
        {
            right = mid - 1;
        }
        else if (tg > a[mid])
        {
            left = mid + 1;
        }
        else if (tg == a[mid]){
            left = mid + 1;
            edge = mid;
        }
        else{
            break;
        }
        mid = left + (right - left) / 2;
    }
    return edge;
}


int main(){
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    int cnt = 0;
    int tg;
    cin >> tg;
    int l = left_edge(a,tg);
    int r = right_edge(a,tg);
    if (l == -1)
    {
        cout << 0;
        return 0;
    }
    cout << r - l + 1;
    
}