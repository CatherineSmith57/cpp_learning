#include <iostream>
#include <vector>
using namespace std;

// 实现Matrix table(row,col)定义row行col列的二维数组, row和col为正整数；

// 实现table(i,j)访问table的第i行第j列的元素，行号和列号从0开始；

// 实现Matrix的输入输出(>>、<<)；

// 实现矩阵加等、乘等运算(+=、*=)，例：Matrix& operator+=(const Matrix&); Matrix& operator*=(const Matrix&)；

// 实现矩阵的赋值运算(=)，例：Matrix& operator=(const Matrix&)

class Matrix{
    public:
        int row,col;
        Matrix(int r = 0 ,int c = 0 ):row(r),col(c){
            
            // 关键：初始化vector的大小，避免访问越界
            if (r > 0 && c > 0) {
                matrix.resize(r);  // 先设置行数
                for (int i = 0; i < r; ++i) {
                    matrix[i].resize(c, 0.0);  // 每行设置列数，初始值0.0
                }
            }
        }
        friend ostream& operator << (ostream &out,Matrix&);
        friend istream& operator >> (istream &in,Matrix&);
        Matrix &operator+= (Matrix&);
        Matrix &operator*= (Matrix&);
        Matrix &operator= (Matrix&);
        double &operator () (int,int);
        
        bool IfOut = 1 ;
        vector<vector<double>> matrix;
        
};


ostream &operator << (ostream &out,Matrix& m){
    for(int i=0;i < m.row;i++)
    {
        for (int j = 0; j < m.col; j++)
        {
            out << m.matrix[i][j];
            if(j != m.col-1)
                cout  << " ";
        }
        if(i != m.row-1)
            cout << endl;
    }
    return out;
}
istream &operator >> (istream &in,Matrix& m){
     for(int i=0;i < m.row;i++)
    {
        for (int j = 0; j < m.col; j++)

            in >> m.matrix[i][j]; // how to use space? it seems wrong.
        }
    return in;
}

Matrix& Matrix::operator= (Matrix& m){
    // 防止自身赋值（如table1 = table1）
    if (this == &m) return *this;

    // 若行列不一致，重新初始化matrix大小
    if (row != m.row || col != m.col) {
        row = m.row;
        col = m.col;
        matrix.resize(row);
        for (int i = 0; i < row; ++i) {
            matrix[i].resize(col);
        }
    }
    for(int i=0;i < m.row;i++)
        for (int j = 0; j < m.col; j++)
            matrix[i][j] = m.matrix[i][j];
    return *this;
}
Matrix& Matrix::operator+= (Matrix& m){
    if(row != m.row || col != m.col)
    {
        cout << "ERROR!" <<endl;
        IfOut = 0;
        return *this;
    }
    
    for(int i=0;i < m.row;i++)
        for (int j = 0; j < m.col; j++)
            matrix[i][j] += m.matrix[i][j];
    return *this;
}
Matrix& Matrix::operator*= (Matrix& m){
    
    if(this->col != m.row)
    {
        cout << "ERROR!" <<endl;
        IfOut = 0;
        return *this;
        
    }
    Matrix temp(row,m.col);
    for(int i=0;i < row;i++)
        for (int j = 0; j < m.col; j++)
            for (int k = 0; k < col; k++)
                temp.matrix[i][j] += matrix[i][k] * m.matrix[k][j];
    *this = temp;
    return *this;
}

double& Matrix::operator () (int i,int j){
    return matrix[i][j];
}



//<-------------------------------------------------------->

int main(){
    int row1,col1,row2,col2;
    cin >> row1 >> col1;
    Matrix table1(row1,col1);
    cin >> table1;

    cin >> row2 >> col2;
    Matrix table2(row2,col2);

    cin >> table2;

    cout << table1(row1/2,col1/2) << endl; //  ?
    
    table1 *= table2;

    if(table1.IfOut) 
        cout << table1 << endl;
    
    table1 += table2;
    if(table1.IfOut) 
        cout << table1 << endl;

    cout << (table1 = table2);
    return 0;
}