#include <iostream>
#include "MatrixPlus.h"
using namespace std;

template<typename T>
void enterMatrix(MatrixPlus<T>& matrix) {
    T x;
    for (size_t i = 0; i < matrix.getRows(); i++)
    {
        for (size_t j = 0; j < matrix.getCols(); j++)
        {
            cin >> x;
            matrix(i,j) = x;
        }
    }
}

template<typename T>
void operation(int m,int n){
        T x;
        MatrixPlus<T> ma(m,n,0.0);
        cout << "Enter matrix elements:" << endl;
        enterMatrix<T>(ma);
        cout << "Matrix entered:" << endl;
        ma.printMatrix();
        cout << "Enter matrix dimensions (rows cols): " << endl;
        cin >> m >> n;
        cout << "Enter another matrix to add:" << endl;
        MatrixPlus<T> mb(m,n,0.0);
        enterMatrix<T>(mb);
        try
        {
            MatrixPlus<T> mc = ma + mb;
            cout << "Sum of matrices:" << endl;
            mc.printMatrix();
        }
        catch(string e)
        {
            cout << "Error: " << e << endl;
        }
}
int main(){
    cout << "Choose test type: 1 for int matrix, 2 for double matrix: " << endl;
    int choice;
    cin >> choice;
    int m,n;
    cout << "Enter matrix dimensions (rows cols): " << endl;
    cin >> m >> n;
    switch (choice)
    {
    case 1:
        operation<int>(m,n);
        break;   
    case 2:
        operation<double>(m,n);
        break;    
    default:
        cout << "Invalid choice!" << endl;
        break;
    }
    cout << "Program ended." << endl;
    return 0;
}