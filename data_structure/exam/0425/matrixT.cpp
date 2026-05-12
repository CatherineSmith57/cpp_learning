#include <iostream>
#include <vector>
using namespace std;

// void transf(vector<vector<int>> &m){
    
// }

int main(){
    int m,n,x;
    cin >> m >> n;
    if (m != n)
    {
        cout << "false";
        return 1;
    }
    vector<vector<int>> matrx(m);
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> x;
            matrx[i].push_back(x);
        }
        
    }
    //transf(matrx);
    
    for (int i = 0; i < m; i++)
    {
        for (int j = i+1; j < n; j++)
        {
            x = matrx[i][j];
            matrx[i][j] = matrx[j][i];
            matrx[j][i] = x;
        }
        
    }
    cout << "true" << endl;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << matrx[i][j] << " ";
        }
        cout << endl;
    }
}