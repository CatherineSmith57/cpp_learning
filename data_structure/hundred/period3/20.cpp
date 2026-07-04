#include <iostream> 
#include <vector>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> list(n);
    for (int i = 0; i < n; i++)
    {
        cin >> list[i];

    }
    int targ;
    cin >> targ;
    for (int i = 0; i < n; i++)
    {
        if (targ == list[i])
        {
            cout << i+1;
            return 0;
        }
    }
    cout << -1;

}