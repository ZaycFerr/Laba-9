#include <iostream>
#include "string_functions.h"
#include "matrix_functions.h"

// Функция для печати матрицы
void PrintMatrix(const Matrix& matrix) {
    std::cout << "Matrix " << matrix.m_ << "x" << matrix.n_ << ":\n";
    if (!matrix.data_) {
        std::cout << "(empty)\n";
        return;
    }

    for (size_t i = 0; i < matrix.m_; ++i) {
        for (size_t j = 0; j < matrix.n_; ++j) {
            std::cout << matrix.data_[i][j] << " ";
        }
        std::cout << "\n";
    }
}

int main() {
    std::cout << "=== Testing String Functions ===\n";

    // Тестирование функций для строк
    const char* str1 = "Hello";
    const char* str2 = " World!";

    char* copied = CopyString(str1);
    std::cout << "CopyString: " << copied << "\n";

    char* concatenated = ConcatinateStrings(str1, str2);
    std::cout << "ConcatinateStrings: " << concatenated << "\n";

    delete[] copied;
    delete[] concatenated;

    std::cout << "\n=== Testing Matrix Functions ===\n";

    // Тестирование функций для матриц
    Matrix mat1, mat2;

    // Создаем матрицы 2x3
    Construct(mat1, 3, 2);
    Construct(mat2, 3, 2);

    // Заполняем матрицы значениями
    mat1.data_[0][0] = 1; mat1.data_[0][1] = 2; mat1.data_[0][2] = 3;
    mat1.data_[1][0] = 4; mat1.data_[1][1] = 5; mat1.data_[1][2] = 6;

    mat2.data_[0][0] = 6; mat2.data_[0][1] = 5; mat2.data_[0][2] = 4;
    mat2.data_[1][0] = 3; mat2.data_[1][1] = 2; mat2.data_[1][2] = 1;

    std::cout << "\nMatrix 1:\n";
    PrintMatrix(mat1);

    std::cout << "\nMatrix 2:\n";
    PrintMatrix(mat2);

    // Тестирование копирования
    Matrix mat1_copy = Copy(mat1);
    std::cout << "\nCopy of matrix 1:\n";
    PrintMatrix(mat1_copy);

    // Тестирование сложения
    Matrix sum = Add(mat1, mat2);
    std::cout << "\nSum of matrices:\n";
    PrintMatrix(sum);

    // Тестирование вычитания
    Matrix diff = Sub(mat1, mat2);
    std::cout << "\nDifference of matrices:\n";
    PrintMatrix(diff);

    // Тестирование транспонирования
    Transposition(mat1);
    std::cout << "\nTransposed matrix 1:\n";
    PrintMatrix(mat1);

    // Тестирование сравнения
    Matrix mat3 = Copy(mat1_copy);
    std::cout << "\nMatrix 1 copy equals to itself: " << (mat1_copy == mat3) << "\n";
    std::cout << "Matrix 1 copy equals to matrix 2: " << (mat1_copy == mat2) << "\n";

    // Освобождение памяти
    Destruct(mat1);
    Destruct(mat2);
    Destruct(mat1_copy);
    Destruct(sum);
    Destruct(diff);
    Destruct(mat3);

    // Тестирование умножения матриц
    Matrix a, b;
    Construct(a, 2, 3);
    Construct(b, 3, 2);

    a.data_[0][0] = 1; a.data_[0][1] = 2; a.data_[0][2] = 3;
    a.data_[1][0] = 4; a.data_[1][1] = 5; a.data_[1][2] = 6;
    a.data_[2][0] = 7; a.data_[2][1] = 8; a.data_[2][2] = 9;

    b.data_[0][0] = 9; b.data_[0][1] = 8;
    b.data_[1][0] = 7; b.data_[1][1] = 6;
    b.data_[2][0] = 5; b.data_[2][1] = 4;

    Matrix product = Mult(a, b);
    std::cout << "\nMatrix multiplication result:\n";
    PrintMatrix(product);

    Destruct(a);
    Destruct(b);
    Destruct(product);

    std::cout << "\nAll tests completed!\n";

    return 0;
}