#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

int n;
vector<long long> a;

int findKth(vector<long long>& A, int k){
    return A[k-1];
}

int main(){
    cin >> n;
    for (int i = 0; i < n; i++)cin >> a[i];
    qsort(0,n-1);
    long long m = (long long)n * (n - 1) / 2;
    long long k = (m + 1) / 2;
    cout << findKth(a, k) << endl;
}