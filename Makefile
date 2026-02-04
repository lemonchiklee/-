# Makefile для проекта шифрования

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Имя исполняемого файла
TARGET = ciphers

# Исходные файлы
SOURCES = main.cpp caesar.cpp playfair.cpp hill.cpp

# Объектные файлы
OBJECTS = $(SOURCES:.cpp=.o)

# Заголовочные файлы
HEADERS = caesar.h playfair.h hill.h

# Правило по умолчанию
all: $(TARGET)

# Линковка
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Компиляция исходных файлов
main.o: main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c main.cpp

caesar.o: caesar.cpp caesar.h
	$(CXX) $(CXXFLAGS) -c caesar.cpp

playfair.o: playfair.cpp playfair.h
	$(CXX) $(CXXFLAGS) -c playfair.cpp

hill.o: hill.cpp hill.h
	$(CXX) $(CXXFLAGS) -c hill.cpp

# Очистка
clean:
	rm -f $(OBJECTS) $(TARGET)

# Пересборка
rebuild: clean all

.PHONY: all clean rebuild
