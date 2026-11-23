#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>

class LabException : public std::exception {
protected:
    std::string message;
public:
    explicit LabException(const std::string& msg) : message(msg) {}
    virtual ~LabException() throw() {}
    virtual const char* what() const throw() { return message.c_str(); }
};

class InvalidIndexException : public LabException {
public:
    explicit InvalidIndexException(int index, int size)
        : LabException("Недопустимый индекс " + std::to_string(index) +
                       ". Допустимый диапазон: 0.." + std::to_string(size - 1)) {}
};

class EmptyArrayException : public LabException {
public:
    EmptyArrayException()
        : LabException("Массив маршрутов пуст. Сначала добавьте хотя бы один маршрут.") {}
};

class FileOpenException : public LabException {
public:
    explicit FileOpenException(const std::string& filename)
        : LabException("Не удалось открыть файл: " + filename +
                       ". Проверьте путь и права доступа.") {}
};

class InvalidInputException : public LabException {
public:
    explicit InvalidInputException(const std::string& details)
        : LabException("Ошибка ввода: " + details) {}
};

#endif