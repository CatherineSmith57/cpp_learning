#include <iostream>
#include <vector>
using namespace std;

void mergeRank(vector<int>& num,vector<int>& temp, int left ,int mid,int right){
    int i = left,
        j = mid+1,
        k = left;
    while (i <= mid && j <= right)
    {
        if (num[i] < num[j])
        {
            temp[k] = num[i];
            i++;
        }
        else{
            temp[k] = num[j];
            j++;
        }
        k++;
    }
    if (i > mid)
    {
        while (j <= right)
        {
            temp[k] = num[j];
            j++;
            k++;
        }
        
    }
    else{
        while (i <= mid)
        {
            temp[k] = num[i];
            i++;
            k++;
        }
        
    }
    for(int x = left;x <= right;x++)
        num[x] = temp[x];
}

void mergeSort(vector<int>& num,vector<int>& temp,int left,int right){
    if (left >= right) return;
    int mid = left + (right- left) / 2;
    mergeSort(num,temp,left,mid);
    mergeSort(num,temp,mid+1,right);
    mergeRank(num,temp,left,mid,right);
    
}

void printvec(vector<int>& path){
    for (int i : path)
        cout << i  << " ";
}

int main(){
    int n;
    cin >> n;
    vector<int> num(n),temp(n);
    for (int i = 0; i < n; i++)
    {
        cin >> num[i];
    }
    mergeSort(num,temp,0,n-1);
    printvec(num);
}