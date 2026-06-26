#include <iostream>
#include <queue>
#include <vector>
#include <sstream>
#include <string>
using namespace std;

int bi_searl(vector<int>& arr,int& k,int left,int right){
    if (left+1 == right)
    {
        return arr[left] == k ? left : right;
    }
    int middle = left + (right - left)/2;
    if (k > arr[middle])
    {
        return bi_searl(arr,k,middle,right);
    }
    else 
    {
        return bi_searl(arr,k,left,middle);
    }
}
//      1 2 2 2 3 4 5 6 7 8
int bi_searl(vector<int>& arr,int k,int n){//   //no recursion
    int left = 0;
    int right = n-1;

    while (left < right-1)
    {
        int middle = left + (right - left)/2;
        if (k < arr[middle])
        {
            right = middle;
        }
        else if (k > arr[middle])
        {
            left = middle;
        }
        else{
            right = middle;
        }
    }
    return arr[left] == k ? left: right;
}
int bi_searh(vector<int>& arr,int k,int n){ //no recursion
    int left = 0;
    int right = n-1;

    while (left < right-1)
    {
        int middle = left + (right - left)/2;
        if (k < arr[middle])
        {
            right = middle;
        }
        else
        {
            left = middle;
        }
    }
    return arr[right] == k ? right : left;
}
int bi_searh(vector<int>& arr,int k,int left,int right){
    if (left+1 == right)
    {
        return arr[right] == k ? right : left;
    }
    int middle = left + (right - left)/2;
    if (k >= arr[middle])
    {
        return bi_searh(arr,k,middle,right);
    }
    else
    {
        return bi_searh(arr,k,left,middle);
    }
    
}
int main(){
    int n;
    cin >> n;
    vector<int> arr;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        arr.push_back(x);
    }
    int k;
    cin >> k;
    if (k < 0)
    {
        cout << 0;
        return 1;
    }
    
    int l = bi_searl(arr,k,n);
    int h = bi_searh(arr,k,n);
    cout << h-l+1;
}