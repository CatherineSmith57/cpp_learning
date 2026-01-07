// matrix calculating
//12.31
// less than 13
#include <iostream>
using namespace std;

void matrixMul(const double matrix1[][4], const double matrix2[][4], double result[][4])
{
    for (size_t i = 0; i < 4; i++)
        for (size_t j = 0; j < 4; j++)
        {
            int k = 0;
            int sum = 0;
            while (k < 4)
            {
                sum += matrix1[i][k] * matrix2[k][j];
                ++k;
            }
            result[i][j] = sum;
            
        }
}
void printMatrix(const double matrix[][4])
{
    for (size_t i = 0; i < 4; i++)
    {
        bool f = 0;
        for (size_t j = 0; j < 4; j++)
        {
            if (f)
            {
                cout << ' ';
            }
            f = 1;
            cout << matrix[i][j];
        }
        cout << '\n';
    }
        
}
int main(){
    double matrix1[4][4] , result[4][4];
    double matrix2[4][4];
    for (size_t i = 0; i < 4; i++)
        for (size_t j = 0; j < 4; j++)
            cin >> matrix1[i][j];    
    for (size_t i = 0; i < 4; i++)
        for (size_t j = 0; j < 4; j++)
            cin >> matrix2[i][j];
    matrixMul(matrix1,matrix2,result);
    printMatrix(result);
}