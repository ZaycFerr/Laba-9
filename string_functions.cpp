#include "string_functions.h"
#include <algorithm>

// Создает копию строки |str|
char* CopyString(const char* str) {
    if (!str) return nullptr;
    
    // Подсчет длины строки
    size_t length = 0;
    while (str[length] != '\0') {
        ++length;
    }
    
    // Выделение памяти для новой строки (+1 для нуль-терминатора)
    char* new_str = new char[length + 1];
    
    // Копирование данных
    std::copy(str, str + length + 1, new_str);
    
    return new_str;
}

// Соединяет две строки в одну новую
char* ConcatinateStrings(const char* a, const char* b) {
    if (!a || !b) return nullptr;
    
    // Подсчет длин строк
    size_t len_a = 0, len_b = 0;
    while (a[len_a] != '\0') ++len_a;
    while (b[len_b] != '\0') ++len_b;
    
    // Выделение памяти для результата
    char* result = new char[len_a + len_b + 1];
    
    // Копирование первой строки
    std::copy(a, a + len_a, result);
    
    // Копирование второй строки
    std::copy(b, b + len_b, result + len_a);
    
    // Добавление нуль-терминатора
    result[len_a + len_b] = '\0';
    
    return result;
}