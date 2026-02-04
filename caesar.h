#ifndef CAESAR_H
#define CAESAR_H

#include <string>

class CaesarCipher {
private:
    int shift;
    std::string alphabet_ru;
    std::string ALPHABET_RU;
    
public:
    CaesarCipher(int s = 3);
    
    void setShift(int s);
    int getShift() const;
    
    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
};

#endif // CAESAR_H
