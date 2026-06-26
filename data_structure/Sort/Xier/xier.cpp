#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

int main() {
    ifstream fin("in.txt");

    vector<int> a;
    int x;
    while (fin >> x) a.push_back(x);

    int n = a.size();
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = a[i];
            int j = i;
            while (j >= gap && a[j - gap] > temp) {
                a[j] = a[j - gap];
                j -= gap;
            }
            a[j] = temp;
        }
    }
    ofstream fout("out.txt");
    for (int i = 0; i < n; i++) {
        if (i) fout << " ";
        fout << a[i];
    }
    return 0;
}