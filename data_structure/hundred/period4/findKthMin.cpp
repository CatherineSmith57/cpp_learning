#include <iostream>
#include <vector>
using namespace std;
//-------find kth min--------------
int quickExchange(vector<int>& arr,int left,int right){
    int pivot = arr[right];
    int i = left;
    for (int j = left; j < right; j++)
    {
        if (arr[j] < pivot)
        {
            swap(arr[i],arr[j]);
            i++;
        }
        
    }
    swap(arr[i],arr[right]);
    return i;
}

int quickSelect(vector<int>& arr,int left,int right,int targetIndex){
    if (left >= right)
    {
        return arr[left];
    }
    int pivotIndex = quickExchange(arr,left,right);
    if (pivotIndex == targetIndex)
    {
        return arr[pivotIndex];
    }
    else if (pivotIndex > targetIndex)
    {
        return quickSelect(arr,left,pivotIndex-1,targetIndex);
    }
    else return quickSelect(arr,pivotIndex+1,right,targetIndex);
}

int main(){
    int n;
    cin >> n;
    vector<int> arr(n);
    int k;
    cin >> k;
    int targetIndex = k-1;
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    cout << quickSelect(arr,0,n-1,targetIndex);
}