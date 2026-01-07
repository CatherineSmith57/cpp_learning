//this is a quick sort written by myself
//Qsort.cpp 2025.12.07 11:28 done


#include <iostream>
#include <vector>
using namespace std;
vector<int> arr;

void Qsort(int left, int right)
{
    int l,r;
    l =left, r = right;
    int mid = arr[left + (right - left)/2]; //避免溢出
    do{
        while(arr[l] < mid) l++;
        while(arr[r] > mid) r--;
        if(l <= r)
        {
            int temp = arr[l];
            arr[l] = arr[r];
            arr[r] = temp;
            l++;// "++" should be put inside to make sense that only when elements are swapped can pointers move
            r--;
        }
        
    }while(l <= r); //"="  saves space
    if(left < r) Qsort(left,r);
    if(l < right) Qsort(l,right);
}

int main(){
    int n;
    cin >> n;
    
    arr.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }
    Qsort(0,n-1);
    for (int i = 0; i < n; i++)
    {
        cout <<  arr[i];
        if(i != n-1)
            cout << " ";
        else cout << endl;
    }
    return 0;
}