#ifndef HILL_H
#define HILL_H

#include <string>
#include <vector>

class HillCipher {
private:
    std::vector<std::vector<int>> keyMatrix;
    int size;
    
    int mod(int a, int m);
    int modInverse(int a, int m);
    int determinant(const std::vector<std::vector<int>>& m);
    std::vector<std::vector<int>> inverseMatrix(const std::vector<std::vector<int>>& m);
    std::string prepareText(const std::string& text);
    
public:
    HillCipher(const std::vector<std::vector<int>>& key = {{3, 3}, {2, 5}});
    
    void setKey(const std::vector<std::vector<int>>& key);
    int getSize() const;
    
    void printKeyMatrix();
    
    std::string encrypt(const std::string& text);
    std::string decrypt(const std::string& text);
};

#endif // HILL_H
