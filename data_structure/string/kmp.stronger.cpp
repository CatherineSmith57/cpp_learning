#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<int> buildNext(const string& pattern) {
    int m = pattern.size();
    vector<int> nxt(m + 1);
    nxt[0] = -1;

    int j = 0;
    int k = -1;
    while (j < m) {
        if (k == -1 || pattern[j] == pattern[k]) {
            ++j;
            ++k;
            nxt[j] = k;
        } else {
            k = nxt[k];
        }
    }
    return nxt;
}

vector<int> buildNextVal(const string& pattern, const vector<int>& nxt) {
    int m = pattern.size();
    vector<int> nextval(m + 1);
    nextval[0] = -1;

    for (int j = 1; j <= m; ++j) {
        int k = nxt[j];
        if (j < m && k != -1 && pattern[j] == pattern[k]) {
            nextval[j] = nextval[k];
        } else {
            nextval[j] = k;
        }
    }
    return nextval;
}

vector<int> kmpSearchAll(const string& text, const string& pattern) {
    vector<int> ans;
    if (pattern.empty()) return ans;

    vector<int> nxt = buildNext(pattern);
    vector<int> nextval = buildNextVal(pattern, nxt);

    int n = text.size();
    int m = pattern.size();
    int i = 0;
    int j = 0;

    while (i < n) {
        if (j == -1 || text[i] == pattern[j]) {
            ++i;
            ++j;
            if (j == m) {
                ans.push_back(i - m);
                j = nxt[j];
            }
        } else {
            j = nextval[j];
        }
    }

    return ans;
}

void printArray(const vector<int>& arr, int endIndexExclusive) {
    for (int i = 0; i < endIndexExclusive; ++i) {
        if (i) cout << ' ';
        cout << arr[i];
    }
    cout << '\n';
}

int main() {
    string text, pattern;
    cin >> text >> pattern;

    vector<int> nxt = buildNext(pattern);
    vector<int> nextval = buildNextVal(pattern, nxt);
    vector<int> pos = kmpSearchAll(text, pattern);

    cout << "next: ";
    printArray(nxt, pattern.size());

    cout << "nextval: ";
    printArray(nextval, pattern.size());

    if (pos.empty()) {
        cout << "match: -1\n";
    } else {
        cout << "match: ";
        for (int i = 0; i < static_cast<int>(pos.size()); ++i) {
            if (i) cout << ' ';
            cout << pos[i];
        }
        cout << '\n';
    }

    return 0;
}
