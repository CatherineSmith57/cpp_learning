// 将图像顺时针旋转90度
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;


int main(){
    int n;
    ifstream fin("in.txt");
    if (fin.fail()) cout << " !";
    fin >> n;
    vector<vector<int>> matrix(n,vector<int>(n));
    for (int i = n-1; i >= 0; i--)  // col
    {
        for (int j = 0; j < n; j++)  //row
            fin >> matrix[j][i];
    }

    
    for  (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << matrix[i][j] << " ";
        cout << endl;
    }
}