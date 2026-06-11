#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int findKth(const vector<int>& A, const vector<int>& B, int k) {
    int m = A.size(), n = B.size();
    int i = 0, j = 0;
    while (true) {
        if (i == m) return B[j + k - 1];
        if (j == n) return A[i + k - 1];
        if (k == 1) return min(A[i], B[j]);
        int p = min(k / 2, m - i);
        int q = min(k / 2, n - j);
        int a = i + p - 1;
        int b = j + q - 1;
        if (A[a] <= B[b]) {
            k -= p;
            i = a + 1;
        } else {
            k -= q;
            j = b + 1;
        }
    }
}

int main() {
    int n;
    cin >> n;
    vector<int> A(n), B(n);
    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < n; ++i) cin >> B[i];
    cout << findKth(A, B, n) << endl;
    return 0;
}