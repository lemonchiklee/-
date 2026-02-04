#include "playfair.h"
#include <iostream>
#include <cctype>

PlayfairCipher::PlayfairCipher(const std::string& k) : key(k) {
    generateMatrix(key);
}

void PlayfairCipher::setKey(const std::string& k) {
    key = k;
    generateMatrix(key);
}

std::string PlayfairCipher::getKey() const {
    return key;
}

void PlayfairCipher::generateMatrix(const std::string& keyword) {
    std::string alphabet = "ABCDEFGHIKLMNOPQRSTUVWXYZ"; // J заменяется на I
    std::string keyUpper;
    
    // Преобразуем ключ в верхний регистр и убираем дубликаты
    for (char c : keyword) {
        if (isalpha(c)) {
            c = toupper(c);
            if (c == 'J') c = 'I';
            if (keyUpper.find(c) == std::string::npos) {
                keyUpper += c;
            }
        }
    }
    
    // Добавляем оставшиеся буквы алфавита
    for (char c : alphabet) {
        if (keyUpper.find(c) == std::string::npos) {
            keyUpper += c;
        }
    }
    
    // Заполняем матрицу
    for (int i = 0; i < 25; i++) {
        matrix[i / 5][i % 5] = keyUpper[i];
    }
}

std::pair<int, int> PlayfairCipher::findPosition(char c) {
    if (c == 'J') c = 'I';
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == c) {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

std::string PlayfairCipher::prepareText(const std::string& text) {
    std::string prepared;
    for (char c : text) {
        if (isalpha(c)) {
            c = toupper(c);
            if (c == 'J') c = 'I';
            prepared += c;
        }
    }
    
    // Разбиваем на пары, вставляя X между одинаковыми буквами
    std::string result;
    for (size_t i = 0; i < prepared.length(); i++) {
        result += prepared[i];
        if (i + 1 < prepared.length() && prepared[i] == prepared[i + 1]) {
            result += 'X';
        }
    }
    
    // Если нечётная длина, добавляем X
    if (result.length() % 2 != 0) {
        result += 'X';
    }
    
    return result;
}

void PlayfairCipher::printMatrix() {
    std::cout << "Матрица Плейфера:" << std::endl;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

std::string PlayfairCipher::encrypt(const std::string& text) {
    std::string prepared = prepareText(text);
    std::string result;
    
    for (size_t i = 0; i < prepared.length(); i += 2) {
        auto [r1, c1] = findPosition(prepared[i]);
        auto [r2, c2] = findPosition(prepared[i + 1]);
        
        if (r1 == r2) {
            // Одна строка - сдвиг вправо
            result += matrix[r1][(c1 + 1) % 5];
            result += matrix[r2][(c2 + 1) % 5];
        } else if (c1 == c2) {
            // Один столбец - сдвиг вниз
            result += matrix[(r1 + 1) % 5][c1];
            result += matrix[(r2 + 1) % 5][c2];
        } else {
            // Прямоугольник - берём углы
            result += matrix[r1][c2];
            result += matrix[r2][c1];
        }
    }
    
    return result;
}

std::string PlayfairCipher::decrypt(const std::string& text) {
    std::string prepared;
    for (char c : text) {
        if (isalpha(c)) {
            prepared += toupper(c);
        }
    }
    
    std::string result;
    
    for (size_t i = 0; i < prepared.length(); i += 2) {
        auto [r1, c1] = findPosition(prepared[i]);
        auto [r2, c2] = findPosition(prepared[i + 1]);
        
        if (r1 == r2) {
            // Одна строка - сдвиг влево
            result += matrix[r1][(c1 + 4) % 5];
            result += matrix[r2][(c2 + 4) % 5];
        } else if (c1 == c2) {
            // Один столбец - сдвиг вверх
            result += matrix[(r1 + 4) % 5][c1];
            result += matrix[(r2 + 4) % 5][c2];
        } else {
            // Прямоугольник - берём углы
            result += matrix[r1][c2];
            result += matrix[r2][c1];
        }
    }
    
    return result;
}
