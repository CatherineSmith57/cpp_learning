#include <iostream>
#include <vector>
#include <cstring>  // 仅用于说明memset错误，实际代码中不用
using namespace std;

class Matrix {
public:
    // 成员变量：行数、列数、动态二维数组（double型）
    int row, col;
    vector<vector<double>> matrix;

    // 构造函数：初始化row/col，并创建row行col列的二维数组（初始值0）
    Matrix(int r = 0, int c = 0) : row(r), col(c) {
        // 关键：初始化vector的大小，避免访问越界
        if (r > 0 && c > 0) {
            matrix.resize(r);  // 先设置行数
            for (int i = 0; i < r; ++i) {
                matrix[i].resize(c, 0.0);  // 每行设置列数，初始值0.0
            }
        }
    }

    // 重载()运算符：访问第i行第j列元素（行号列号从0开始）
    // 提供两个版本：非const（可修改）和const（只读）
    double& operator()(int i, int j) {
        // 安全检查：越界则输出ERROR并终止程序（或抛异常）
        if (i < 0 || i >= row || j < 0 || j >= col) {
            cerr << "ERROR! Index out of range" << endl;
            exit(1);  // 终止程序，也可抛异常（更优雅）
        }
        return matrix[i][j];
    }
    const double& operator()(int i, int j) const {
        if (i < 0 || i >= row || j < 0 || j >= col) {
            cerr << "ERROR! Index out of range" << endl;
            exit(1);
        }
        return matrix[i][j];
    }

    // 重载<<：输出矩阵（row行col列，元素空格分隔，每行换行）
    friend ostream& operator<<(ostream& out, const Matrix& m) {
        for (int i = 0; i < m.row; ++i) {
            for (int j = 0; j < m.col; ++j) {
                out << m.matrix[i][j];
                if (j != m.col - 1) out << " ";  // 列之间加空格，最后一列不加
            }
            out << endl;  // 每行结束换行
        }
        return out;
    }

    // 重载>>：输入矩阵（按行优先输入row*col个数据）
    friend istream& operator>>(istream& in, Matrix& m) {
        
        
        // 按行优先读取所有元素
        for (int i = 0; i < m.row; ++i) {
            for (int j = 0; j < m.col; ++j) {
                in >> m.matrix[i][j];
            }
        }
        return in;
    }

    // 重载=：赋值运算符（深拷贝，避免浅拷贝）
    Matrix& operator=(const Matrix& m) {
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

        // 逐元素拷贝
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < col; ++j) {
                matrix[i][j] = m.matrix[i][j];
            }
        }
        return *this;  // 返回自身，支持链式赋值（如a = b = c）
    }

    // 重载+=：矩阵加等（要求行列完全一致）
    Matrix& operator+=(const Matrix& m) {
        // 检查加法规则：行列必须一致
        if (row != m.row || col != m.col) {
            cerr << "ERROR!" << endl;
            return *this;  // 返回自身，避免程序崩溃
        }

        // 逐元素相加（修改自身，而非临时对象）
        for (int i = 0; i < row; ++i) {
            for (int j = 0; j < col; ++j) {
                matrix[i][j] += m.matrix[i][j];
            }
        }
        return *this;
    }

    // 重载*=：矩阵乘等（要求当前矩阵的列 = 右矩阵的行）
    Matrix& operator*=(const Matrix& m) {
        // 检查乘法规则：当前矩阵的列 == 右矩阵的行
        if (col != m.row) {
            cerr << "ERROR!" << endl;
            return *this;
        }

        // 创建临时矩阵存储结果（当前行 × 右矩阵列）
        Matrix temp(row, m.col);
        // 矩阵乘法核心逻辑：三重循环
        for (int i = 0; i < row; ++i) {          // 当前矩阵的行
            for (int j = 0; j < m.col; ++j) {     // 右矩阵的列
                for (int k = 0; k < col; ++k) {   // 公共维度（当前列=右矩阵行）
                    temp.matrix[i][j] += matrix[i][k] * m.matrix[k][j];
                }
            }
        }

        // 将临时矩阵赋值给自身（修改自身）
        *this = temp;
        return *this;
    }
};

int main() {
    int row1, col1, row2, col2;

    // 输入table1的行列和数据
    cin >> row1 >> col1;
    Matrix table1(row1, col1);
    cin >> table1;

    // 输入table2的行列和数据
    cin >> row2 >> col2;
    Matrix table2(row2, col2);
    cin >> table2;

    // 1. 输出table1(row1/2, col1/2)（整数除法，如3/2=1）
    cout << table1(row1 / 2, col1 / 2) << endl;
    cout << endl;  // 每个输出间隔一行（按题目要求）

    // 2. 输出table1 *= table2（先运算，再输出）
    Matrix temp_mult = table1;  // 保存原table1，避免运算后影响后续
    temp_mult *= table2;
    // 若运算不合法，operator*=已输出ERROR!，此处直接输出结果（或空）
    cout << temp_mult << endl;
    cout << endl;

    // 3. 输出table1 += table2（先恢复table1，再运算）
    Matrix temp_add = table1;
    temp_add += table2;
    cout << temp_add << endl;
    cout << endl;

    // 4. 输出table1 = table2
    Matrix temp_assign = table1;
    temp_assign = table2;
    cout << temp_assign << endl;

    return 0;
}