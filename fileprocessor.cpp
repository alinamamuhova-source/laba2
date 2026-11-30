#include "FileProcessor.h"
#include "Exceptions.h"
#include <fstream>
#include <sstream>
#include <cctype>

bool containsTwoDigitNumber(const std::string& line) {
    int digitCount = 0;
    for (std::size_t i = 0; i < line.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(line[i]);
        if (std::isdigit(ch)) {
            ++digitCount;
        } else {
            if (digitCount == 2) return true;
            digitCount = 0;
        }
    }
    return digitCount == 2;
}

void processFile(const std::string& filename, std::ostream& out) {
    std::ifstream file(filename.c_str());
    if (!file.is_open())
        throw FileOpenException(filename);

    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();

    std::string line;
    int lineNumber = 0;
    int printed = 0;

    while (std::getline(buffer, line)) {
        ++lineNumber;
        if (!containsTwoDigitNumber(line)) {
            out << "Строка " << lineNumber << ": " << line << "\n";
            ++printed;
        }
    }

    if (printed == 0)
        out << "Нет строк, не содержащих двузначных чисел.\n";
}

void createFileInteractive(const std::string& filename, std::istream& in, std::ostream& out) {
    std::ofstream file(filename.c_str());
    if (!file.is_open())
        throw FileOpenException(filename);

    out << "Вводите строки текста (пустая строка — завершение):\n";
    std::string line;
    while (true) {
        if (!std::getline(in, line)) break;
        if (line.empty()) break;
        file << line << "\n";
    }
    file.close();
    out << "Файл \"" << filename << "\" создан.\n";
}