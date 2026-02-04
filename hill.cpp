#include "hill.h"
#include <iostream>
#include <stdexcept>
#include <cctype>

HillCipher::HillCipher(const std::vector<std::vector<int>>& key) {
    keyMatrix = key;
    size = key.size();
}

void HillCipher::setKey(const std::vector<std::vector<int>>& key) {
    keyMatrix = key;
    size = key.size();
}

int HillCipher::getSize() const {
    return size;
}

int HillCipher::mod(int a, int m) {
    return ((a % m) + m) % m;
}

int HillCipher::modInverse(int a, int m) {
    a = mod(a, m);
    for (int x = 1; x < m; x++) {
        if (mod(a * x, m) == 1) {
            return x;
        }
    }
    return -1; // Обратный элемент не существует
}

int HillCipher::determinant(const std::vector<std::vector<int>>& m) {
    if (m.size() == 2) {
        return mod(m[0][0] * m[1][1] - m[0][1] * m[1][0], 26);
    }
    // Для матрицы 3x3
    int det = 0;
    for (int i = 0; i < 3; i++) {
        det += m[0][i] * (m[1][(i+1)%3] * m[2][(i+2)%3] - m[1][(i+2)%3] * m[2][(i+1)%3]);
    }
    return mod(det, 26);
}

std::vector<std::vector<int>> HillCipher::inverseMatrix(const std::vector<std::vector<int>>& m) {
    int det = determinant(m);
    int detInv = modInverse(det, 26);
    
    if (detInv == -1) {
        throw std::runtime_error("Матрица не имеет обратной по модулю 26!");
    }
    
    std::vector<std::vector<int>> inv(size, std::vector<int>(size));
    
    if (size == 2) {
        inv[0][0] = mod(m[1][1] * detInv, 26);
        inv[0][1] = mod(-m[0][1] * detInv, 26);
        inv[1][0] = mod(-m[1][0] * detInv, 26);
        inv[1][1] = mod(m[0][0] * detInv, 26);
    } else if (size == 3) {
        // Матрица алгебраических дополнений
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int minor = m[(i+1)%3][(j+1)%3] * m[(i+2)%3][(j+2)%3] 
                          - m[(i+1)%3][(j+2)%3] * m[(i+2)%3][(j+1)%3];
                inv[j][i] = mod(minor * detInv, 26);
            }
        }
    }
    
    return inv;
}

std::string HillCipher::prepareText(const std::string& text) {
    std::string prepared;
    for (char c : text) {
        if (isalpha(c)) {
            prepared += toupper(c);
        }
    }
    
    // Дополняем до кратности размеру матрицы
    while (prepared.length() % size != 0) {
        prepared += 'X';
    }
    
    return prepared;
}

void HillCipher::printKeyMatrix() {
    std::cout << "Ключевая матрица " << size << "x" << size << ":" << std::endl;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            std::cout << keyMatrix[i][j] << "\t";
        }
        std::cout << std::endl;
    }
}

std::string HillCipher::encrypt(const std::string& text) {
    std::string prepared = prepareText(text);
    std::string result;
    
    for (size_t i = 0; i < prepared.length(); i += size) {
        std::vector<int> block(size);
        for (int j = 0; j < size; j++) {
            block[j] = prepared[i + j] - 'A';
        }
        
        // Умножение матрицы на вектор
        for (int row = 0; row < size; row++) {
            int sum = 0;
            for (int col = 0; col < size; col++) {
                sum += keyMatrix[row][col] * block[col];
            }
            result += (char)(mod(sum, 26) + 'A');
        }
    }
    
    return result;
}

std::string HillCipher::decrypt(const std::string& text) {
    std::string prepared = prepareText(text);
    
    std::vector<std::vector<int>> invMatrix;
    try {
        invMatrix = inverseMatrix(keyMatrix);
    } catch (const std::runtime_error& e) {
        return "Ошибка: " + std::string(e.what());
    }
    
    std::string result;
    
    for (size_t i = 0; i < prepared.length(); i += size) {
        std::vector<int> block(size);
        for (int j = 0; j < size; j++) {
            block[j] = prepared[i + j] - 'A';
        }
        
        // Умножение обратной матрицы на вектор
        for (int row = 0; row < size; row++) {
            int sum = 0;
            for (int col = 0; col < size; col++) {
                sum += invMatrix[row][col] * block[col];
            }
            result += (char)(mod(sum, 26) + 'A');
        }
    }
    
    return result;
}
