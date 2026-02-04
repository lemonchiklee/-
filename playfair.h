#ifndef PLAYFAIR_H
#define PLAYFAIR_H

#include <string>
#include <utility>

class PlayfairCipher {
private:
    char matrix[5][5];
    std::string key;
    
    void generateMatrix(const std::string& keyword);
    std::pair<int, int> findPosition(char c);
    std::string prepareText(const std::string& text);
    
public:
    PlayfairCipher(const std::string& k = "KEYWORD");
    
    void setKey(const std::string& k);
    std::string getKey() const;
    
    void printMatrix();
    
    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
};

#endif // PLAYFAIR_H
