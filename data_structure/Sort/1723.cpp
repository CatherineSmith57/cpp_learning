#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    ifstream fin("in.txt");
    istream& in = fin ? static_cast<istream&>(fin) : cin;

    int n;
    in >> n;

    vector<long long> xs(n), ys(n);
    for (int i = 0; i < n; ++i) {
        in >> xs[i] >> ys[i];
    }

    sort(xs.begin(), xs.end());
    sort(ys.begin(), ys.end());

    vector<long long> shifted(n);
    for (int i = 0; i < n; ++i) {
        shifted[i] = xs[i] - i;
    }
    sort(shifted.begin(), shifted.end());

    const long long y_mid = ys[n / 2];
    const long long x_start = shifted[n / 2];

    long long answer = 0;
    for (int i = 0; i < n; ++i) {
        answer += llabs(ys[i] - y_mid);
        answer += llabs(shifted[i] - x_start);
    }

    cout << answer;
    return 0;
}
