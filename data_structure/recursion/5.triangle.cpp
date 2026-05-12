
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
int n;
void mk_tri(vector<vector<int>>& tri,int row){
    if (row + 1 > n)
    {
        return ;
    }
    tri[row][0] = 1;
    if (row > 0)    
        tri[row][row] = 1;
    for (int i = 1; i < row+1; i++)
    {
        tri[row][i] = tri[row-1][i]+tri[row-1][i-1];
    }
    mk_tri(tri,row+1);
}

int main(){
    
    cin >> n;
    vector<vector<int>> tri(n,vector<int>(n));
    mk_tri(tri,0);
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j <= i; j++)
        {
            cout << tri[i][j] << " ";
        }
        cout << endl;
    }
    
}