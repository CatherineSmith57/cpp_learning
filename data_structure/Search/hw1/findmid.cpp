#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
using namespace std;

int n;
vector<long long> a;

long long countPairs(long long mid) {
    long long cnt = 0;
    int j = 0;
    for (int i = 0; i < n; ++i) {
        if (j < i + 1) j = i + 1;
        while (j < n && a[j] - a[i] <= mid) ++j;
        cnt += (j - i - 1);
    }
    return cnt;
}

int main() {
    ifstream fin("in.txt");
    fin >> n;
    a.resize(n);
    for (int i = 0; i < n; ++i) fin>> a[i];
    sort(a.begin(), a.end());
    long long m = (long long)n * (n - 1) / 2;
    long long k = (m + 1) / 2;
    long long lo = 0, hi = a.back() - a.front();
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (countPairs(mid) >= k) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << endl;
    return 0;
}