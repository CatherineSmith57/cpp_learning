#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
using namespace std;

int n;
vector<long long> a;

long long countPairs(long long d) {
    long long cnt = 0;
    int j = 0;

    for (int i = 0; i < n; i++) {
        while (j < n && a[j] - a[i] <= d) j++;
        cnt += (j - i - 1);
    }

    return cnt;
}

int main() {
    ifstream fin("in.txt");
    //ofstream fout("out.txt");

    fin >> n;
    a.resize(n);

    for (int i = 0; i < n; i++) {
        fin >> a[i];
    }

    sort(a.begin(), a.end());

    long long m = 1LL * n * (n - 1) / 2;
    long long k = (m % 2 == 0) ? (m / 2) : (m / 2 + 1);

    long long l = 0, r = a[n - 1] - a[0];

    while (l < r) {
        long long mid = (l + r) / 2;
        if (countPairs(mid) >= k) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }

    cout << l;

    return 0;
}