#include "matrix_functions.h"
#include <algorithm>

// Создает заполненную нулями матрицу n x m
void Construct(Matrix& out, size_t n, size_t m) {
    // Очищаем существующие данные
    Destruct(out);
    
    out.n_ = n;
    out.m_ = m;
    
    if (n == 0 || m == 0) {
        out.data_ = nullptr;
        return;
    }
    
    // Выделяем память для строк
    out.data_ = new int*[m];
    
    // Выделяем память для каждой строки и заполняем нулями
    for (size_t i = 0; i < m; ++i) {
        out.data_[i] = new int[n];
        std::fill(out.data_[i], out.data_[i] + n, 0);
    }
}

// Освобождает выделенную память
void Destruct(Matrix& in) {
    if (in.data_) {
        for (size_t i = 0; i < in.m_; ++i) {
            delete[] in.data_[i];
        }
        delete[] in.data_;
        in.data_ = nullptr;
    }
    in.n_ = 0;
    in.m_ = 0;
}

// Создает копию матрицы |matrix|
Matrix Copy(const Matrix& matrix) {
    Matrix result;
    
    if (matrix.n_ == 0 || matrix.m_ == 0 || !matrix.data_) {
        result.n_ = 0;
        result.m_ = 0;
        result.data_ = nullptr;
        return result;
    }
    
    result.n_ = matrix.n_;
    result.m_ = matrix.m_;
    
    // Выделяем память для строк
    result.data_ = new int*[matrix.m_];
    
    // Копируем данные
    for (size_t i = 0; i < matrix.m_; ++i) {
        result.data_[i] = new int[matrix.n_];
        std::copy(matrix.data_[i], matrix.data_[i] + matrix.n_, result.data_[i]);
    }
    
    return result;
}

// Возвращает сумму двух матриц
Matrix Add(const Matrix& a, const Matrix& b) {
    Matrix result;
    
    // Проверка возможности сложения
    if (a.n_ != b.n_ || a.m_ != b.m_ || !a.data_ || !b.data_) {
        // Возвращаем пустую матрицу
        result.n_ = 0;
        result.m_ = 0;
        result.data_ = nullptr;
        return result;
    }
    
    Construct(result, a.n_, a.m_);
    
    // Выполняем сложение
    for (size_t i = 0; i < a.m_; ++i) {
        for (size_t j = 0; j < a.n_; ++j) {
            result.data_[i][j] = a.data_[i][j] + b.data_[i][j];
        }
    }
    
    return result;
}

// Возвращает разницу двух матриц
Matrix Sub(const Matrix& a, const Matrix& b) {
    Matrix result;
    
    // Проверка возможности вычитания
    if (a.n_ != b.n_ || a.m_ != b.m_ || !a.data_ || !b.data_) {
        // Возвращаем пустую матрицу
        result.n_ = 0;
        result.m_ = 0;
        result.data_ = nullptr;
        return result;
    }
    
    Construct(result, a.n_, a.m_);
    
    // Выполняем вычитание
    for (size_t i = 0; i < a.m_; ++i) {
        for (size_t j = 0; j < a.n_; ++j) {
            result.data_[i][j] = a.data_[i][j] - b.data_[i][j];
        }
    }
    
    return result;
}

// Возвращает произведение двух матриц
Matrix Mult(const Matrix& a, const Matrix& b) {
    Matrix result;
    
    // Проверка возможности умножения
    if (a.n_ != b.m_ || !a.data_ || !b.data_) {
        // Возвращаем пустую матрицу
        result.n_ = 0;
        result.m_ = 0;
        result.data_ = nullptr;
        return result;
    }
    
    // Результирующая матрица имеет размеры: строки от a, столбцы от b
    Construct(result, b.n_, a.m_);
    
    // Выполняем умножение матриц
    for (size_t i = 0; i < a.m_; ++i) {
        for (size_t j = 0; j < b.n_; ++j) {
            result.data_[i][j] = 0;
            for (size_t k = 0; k < a.n_; ++k) {
                result.data_[i][j] += a.data_[i][k] * b.data_[k][j];
            }
        }
    }
    
    return result;
}

// Транспонирование матрицы
void Transposition(Matrix& matrix) {
    if (!matrix.data_ || matrix.n_ == 0 || matrix.m_ == 0) {
        return;
    }
    
    // Создаем новую транспонированную матрицу
    Matrix transposed;
    Construct(transposed, matrix.m_, matrix.n_);
    
    // Заполняем транспонированную матрицу
    for (size_t i = 0; i < matrix.m_; ++i) {
        for (size_t j = 0; j < matrix.n_; ++j) {
            transposed.data_[j][i] = matrix.data_[i][j];
        }
    }
    
    // Удаляем старую матрицу и заменяем на транспонированную
    Destruct(matrix);
    matrix = transposed;
}

// Сравнение двух матриц
bool operator==(const Matrix& a, const Matrix& b) {
    // Проверка размеров
    if (a.n_ != b.n_ || a.m_ != b.m_) {
        return false;
    }
    
    // Проверка указателей (обе матрицы пустые или обе не пустые)
    if ((!a.data_ && b.data_) || (a.data_ && !b.data_)) {
        return false;
    }
    
    // Если обе матрицы пустые
    if (!a.data_ && !b.data_) {
        return true;
    }
    
    // Поэлементное сравнение
    for (size_t i = 0; i < a.m_; ++i) {
        for (size_t j = 0; j < a.n_; ++j) {
            if (a.data_[i][j] != b.data_[i][j]) {
                return false;
            }
        }
    }
    
    return true;
}