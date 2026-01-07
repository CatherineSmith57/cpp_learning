#include <iostream>
#include "Matrix.h"

int main() {
    // 示例：3x4 矩阵
    Matrix<int> m(3, 4);
    for (size_t i = 0; i < m.rows(); ++i) {
        for (size_t j = 0; j < m.cols(); ++j) {
            int x;
            std::cin >> x;
            m(i, j) = x;
        }
    }

    // 打印
    for (size_t i = 0; i < m.rows(); ++i) {
        for (size_t j = 0; j < m.cols(); ++j) {
            std::cout << m(i, j) << (j + 1 == m.cols() ? '\n' : ' ');
        }
    }

    // 拷贝并调整大小
    Matrix<int> copy = m;
    copy.resize(2, 3);
    std::cout << "\nResized copy (2x3):\n";
    for (size_t i = 0; i < copy.rows(); ++i) {
        for (size_t j = 0; j < copy.cols(); ++j) {
            std::cout << copy(i, j) << (j + 1 == copy.cols() ? '\n' : ' ');
        }
    }

    return 0;
}