#include "caesar.h"
#include <cctype>

CaesarCipher::CaesarCipher(int s) : shift(s) {
    alphabet_ru = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    ALPHABET_RU = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
}

void CaesarCipher::setShift(int s) {
    shift = s;
}

int CaesarCipher::getShift() const {
    return shift;
}

std::string CaesarCipher::encrypt(const std::string& text) {
    std::string result;
    
    for (size_t i = 0; i < text.length();) {
        unsigned char c = text[i];
        
        // Проверка на латиницу
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += (c - base + shift) % 26 + base;
            i++;
        }
        // Проверка на кириллицу (UTF-8: 2 байта)
        else if ((c & 0xC0) == 0xC0 && i + 1 < text.length()) {
            std::string ch = text.substr(i, 2);
            size_t pos = alphabet_ru.find(ch);
            
            if (pos != std::string::npos && pos % 2 == 0) {
                size_t idx = pos / 2;
                size_t new_idx = (idx + shift) % 33;
                result += alphabet_ru.substr(new_idx * 2, 2);
            } else {
                pos = ALPHABET_RU.find(ch);
                if (pos != std::string::npos && pos % 2 == 0) {
                    size_t idx = pos / 2;
                    size_t new_idx = (idx + shift) % 33;
                    result += ALPHABET_RU.substr(new_idx * 2, 2);
                } else {
                    result += ch;
                }
            }
            i += 2;
        } else {
            result += c;
            i++;
        }
    }
    return result;
}

std::string CaesarCipher::decrypt(const std::string& text) {
    std::string result;
    
    for (size_t i = 0; i < text.length();) {
        unsigned char c = text[i];
        
        // Проверка на латиницу
        if (isalpha(c)) {
            char base = isupper(c) ? 'A' : 'a';
            result += (c - base + 26 - shift % 26) % 26 + base;
            i++;
        }
        // Проверка на кириллицу (UTF-8: 2 байта)
        else if ((c & 0xC0) == 0xC0 && i + 1 < text.length()) {
            std::string ch = text.substr(i, 2);
            size_t pos = alphabet_ru.find(ch);
            
            if (pos != std::string::npos && pos % 2 == 0) {
                size_t idx = pos / 2;
                size_t new_idx = (idx + 33 - shift % 33) % 33;
                result += alphabet_ru.substr(new_idx * 2, 2);
            } else {
                pos = ALPHABET_RU.find(ch);
                if (pos != std::string::npos && pos % 2 == 0) {
                    size_t idx = pos / 2;
                    size_t new_idx = (idx + 33 - shift % 33) % 33;
                    result += ALPHABET_RU.substr(new_idx * 2, 2);
                } else {
                    result += ch;
                }
            }
            i += 2;
        } else {
            result += c;
            i++;
        }
    }
    return result;
}
