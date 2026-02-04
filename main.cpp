#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>

#include "caesar.h"
#include "playfair.h"
#include "hill.h"

using namespace std;

// Очистка буфера ввода
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Чтение текста из файла
string readFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось открыть файл '" << filename << "'" << endl;
        return "";
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    cout << "Файл успешно прочитан!" << endl;
    return buffer.str();
}

// Запись текста в файл
bool writeToFile(const string& filename, const string& text) {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Ошибка: не удалось создать файл '" << filename << "'" << endl;
        return false;
    }
    
    file << text;
    file.close();
    
    cout << "Результат сохранён в файл '" << filename << "'" << endl;
    return true;
}

// Меню выбора источника ввода
string getInputText() {
    cout << "\nОткуда взять текст?" << endl;
    cout << "1. Ввести с клавиатуры" << endl;
    cout << "2. Загрузить из файла" << endl;
    cout << "Ваш выбор: ";
    
    int choice;
    cin >> choice;
    clearInput();
    
    string text;
    
    if (choice == 2) {
        cout << "Введите путь к файлу: ";
        string filename;
        getline(cin, filename);
        text = readFromFile(filename);
    } else {
        cout << "Введите текст (для многострочного ввода введите END на отдельной строке):" << endl;
        string line;
        while (getline(cin, line)) {
            if (line == "END") break;
            if (!text.empty()) text += "\n";
            text += line;
        }
    }
    
    return text;
}

// Меню сохранения результата
void saveResult(const string& result) {
    cout << "\nСохранить результат в файл?" << endl;
    cout << "1. Да" << endl;
    cout << "2. Нет (только показать)" << endl;
    cout << "Ваш выбор: ";
    
    int choice;
    cin >> choice;
    clearInput();
    
    if (choice == 1) {
        cout << "Введите имя файла для сохранения: ";
        string filename;
        getline(cin, filename);
        writeToFile(filename, result);
    }
    
    // Показываем результат (первые 500 символов если текст большой)
    cout << "\n>>> Результат";
    if (result.length() > 500) {
        cout << " (первые 500 символов)";
    }
    cout << ":" << endl;
    cout << "----------------------------------------" << endl;
    cout << result.substr(0, 500);
    if (result.length() > 500) {
        cout << "\n... (всего " << result.length() << " символов)";
    }
    cout << endl;
    cout << "----------------------------------------" << endl;
}

// Главное меню
void showMainMenu() {
    cout << "\n========================================" << endl;
    cout << "     ПРОГРАММА ШИФРОВАНИЯ ТЕКСТА" << endl;
    cout << "========================================" << endl;
    cout << "1. Шифр Цезаря" << endl;
    cout << "2. Шифр Плейфера" << endl;
    cout << "3. Матричный шифр (Хилла)" << endl;
    cout << "0. Выход" << endl;
    cout << "----------------------------------------" << endl;
    cout << "Выберите шифр: ";
}

// Подменю действий
int showActionMenu() {
    cout << "\nВыберите действие:" << endl;
    cout << "1. Зашифровать текст" << endl;
    cout << "2. Расшифровать текст" << endl;
    cout << "0. Назад" << endl;
    cout << "Ваш выбор: ";
    
    int choice;
    cin >> choice;
    clearInput();
    return choice;
}

// ==================== ШИФР ЦЕЗАРЯ ====================
void caesarMenu() {
    cout << "\n--- ШИФР ЦЕЗАРЯ ---" << endl;
    cout << "Введите величину сдвига (число): ";
    
    int shift;
    cin >> shift;
    clearInput();
    
    CaesarCipher caesar(shift);
    
    int action;
    do {
        action = showActionMenu();
        
        if (action == 1 || action == 2) {
            string text = getInputText();
            
            if (text.empty()) {
                cout << "Текст пуст или не удалось прочитать!" << endl;
                continue;
            }
            
            string result;
            if (action == 1) {
                result = caesar.encrypt(text);
                cout << "\n=== ШИФРОВАНИЕ ЗАВЕРШЕНО ===" << endl;
            } else {
                result = caesar.decrypt(text);
                cout << "\n=== РАСШИФРОВКА ЗАВЕРШЕНА ===" << endl;
            }
            
            saveResult(result);
        }
    } while (action != 0);
}

// ==================== ШИФР ПЛЕЙФЕРА ====================
void playfairMenu() {
    cout << "\n--- ШИФР ПЛЕЙФЕРА ---" << endl;
    cout << "(Примечание: работает только с латиницей, J заменяется на I)" << endl;
    cout << "Введите ключевое слово: ";
    
    string key;
    getline(cin, key);
    
    PlayfairCipher playfair(key);
    
    cout << endl;
    playfair.printMatrix();
    
    int action;
    do {
        action = showActionMenu();
        
        if (action == 1 || action == 2) {
            string text = getInputText();
            
            if (text.empty()) {
                cout << "Текст пуст или не удалось прочитать!" << endl;
                continue;
            }
            
            string result;
            if (action == 1) {
                result = playfair.encrypt(text);
                cout << "\n=== ШИФРОВАНИЕ ЗАВЕРШЕНО ===" << endl;
            } else {
                result = playfair.decrypt(text);
                cout << "\n=== РАСШИФРОВКА ЗАВЕРШЕНА ===" << endl;
            }
            
            saveResult(result);
        }
    } while (action != 0);
}

// ==================== МАТРИЧНЫЙ ШИФР (ХИЛЛА) ====================
void hillMenu() {
    cout << "\n--- МАТРИЧНЫЙ ШИФР (ХИЛЛА) ---" << endl;
    cout << "(Примечание: работает только с латиницей)" << endl;
    cout << "Введите размер ключевой матрицы (2 или 3): ";
    
    int size;
    cin >> size;
    
    if (size != 2 && size != 3) {
        cout << "Неверный размер! Используется матрица 2x2." << endl;
        size = 2;
    }
    
    vector<vector<int>> key(size, vector<int>(size));
    
    cout << "Введите элементы ключевой матрицы " << size << "x" << size << ":" << endl;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            cout << "  Элемент [" << i << "][" << j << "]: ";
            cin >> key[i][j];
        }
    }
    clearInput();
    
    HillCipher hill(key);
    
    cout << endl;
    hill.printKeyMatrix();
    
    int action;
    do {
        action = showActionMenu();
        
        if (action == 1 || action == 2) {
            string text = getInputText();
            
            if (text.empty()) {
                cout << "Текст пуст или не удалось прочитать!" << endl;
                continue;
            }
            
            string result;
            if (action == 1) {
                result = hill.encrypt(text);
                cout << "\n=== ШИФРОВАНИЕ ЗАВЕРШЕНО ===" << endl;
            } else {
                result = hill.decrypt(text);
                cout << "\n=== РАСШИФРОВКА ЗАВЕРШЕНА ===" << endl;
            }
            
            saveResult(result);
        }
    } while (action != 0);
}

// ==================== ГЛАВНАЯ ФУНКЦИЯ ====================
int main() {
    int choice;
    
    do {
        showMainMenu();
        cin >> choice;
        clearInput();
        
        switch (choice) {
            case 1:
                caesarMenu();
                break;
            case 2:
                playfairMenu();
                break;
            case 3:
                hillMenu();
                break;
            case 0:
                cout << "\nДо свидания!" << endl;
                break;
            default:
                cout << "\nНеверный выбор! Попробуйте снова." << endl;
        }
    } while (choice != 0);
    
    return 0;
}
