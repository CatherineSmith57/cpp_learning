#ifndef MATRIXPLUS_H
#define MATRIXPLUS_H
#include <iostream>

template <typename T>
class MatrixPlus
{
private:
    int rols;
    int cols;
    T *data;
public:

    MatrixPlus() = default;
    MatrixPlus(int r, int c , const T& init = T()) : rols(r), cols(c) {
        data = new T[rols * cols];
        for (int i = 0; i < rols * cols; ++i) {
            data[i] = init;
        }
    }
    ~MatrixPlus(){
        delete[] data;
    }
    T& operator()(int r, int c) {
        return data[r * cols + c];
    }
    MatrixPlus<T> operator+(MatrixPlus<T>& another){
        if (rols != another.rols || cols != another.cols)
        {
            throw "The two matrices have different dimensions!";
        }
        MatrixPlus<T> result(rols, cols);
        for (int i = 0; i < rols; ++i) {
            for (int j = 0; j < cols; ++j) {
                result(i, j) =(*this) (i, j) + another(i, j);
            }
        }
        return result;
    }
    void printMatrix() {
        for (int i = 0; i < rols; ++i) {
            for (int j = 0; j < cols; ++j) {
                std::cout << (*this)(i, j) << " ";
            }
            std::cout << std::endl;
        }
    }
    int getRows() const {
        return rols;
    }
    int getCols() const {
        return cols;
    }
};




#endif