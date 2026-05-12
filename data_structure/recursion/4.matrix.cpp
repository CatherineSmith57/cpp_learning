/*
【输出形式】 

     输出一个正方形矩阵，其中元素按顺时针顺序螺旋排列，元素的值为1~n2之间的正整数。



【样例输入】

     3


【样例输出】
[

[ 1, 2, 3 ],

[ 8, 9, 4 ],

[ 7, 6, 5 ]

]*/

#include <fstream>
#include <iostream>
#include <vector>
using namespace std;
void fill_num(vector<vector<int>>& matrix,int margin,int n,int start);

class Solution{
public:
    vector<vector<int>> generateMatrix(int n){ 
        vector<vector<int>> matrix(n,vector<int>(n));
        fill_num(matrix,0,n,1);
        return matrix;
    }
};

void fill_num(vector<vector<int>>& matrix,int margin,int n,int start){
    if (n < margin)
    {
        return;
    }
    for (int i = margin; i < n; i++)         // line 1
    {
        matrix[margin][i] = start;
        start++;
    }
    for (int i = margin+1; i < n; i++)         // col n-1
    {
        matrix[i][n-1] = start;
        start++;
    }
    for (int i = n-2; i >= margin;i--)         // line n-1
    {
        matrix[n-1][i] = start;
        start++;
    }
    for (int i = n-2; i > margin;i--)         // col 0  ///!
    {
        matrix[i][margin] = start;
        start++;
    }
    fill_num(matrix,margin+1,n-1,start);
}

int main(){
    int n;
    Solution solu;
    ifstream fin("in.txt");
    fin >> n;
    vector<vector<int>> matrix(n,vector<int>(n));
    matrix = solu.generateMatrix(n);
    cout << "[" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "[";
        for (int j = 0; j < n; j++)
        {
            if (!j)
            {
                cout << matrix[i][j] ;
            }
            else cout << "," << matrix[i][j] ;
        }
        if (i != n-1)
        {
            cout << "]," << endl ;
        }
        else cout << "]" << endl;
    }
    cout << "]";

}