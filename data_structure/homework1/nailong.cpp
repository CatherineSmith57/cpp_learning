#include <iostream>
#include <vector>
using namespace std;


int main() {
    int n,k;
    cin >> n >> k;
    typedef unsigned messages;
    vector<messages> message(n+1);
    for (int i = 1; i <= n; i++)
    {
        cin >> message[i];
    }
    message[0] = -1;
    if (message[k-1] == 0 || message[k+1] == 1)
        cout << "Yes";
    else cout << "No";
    

    return 0;
}

