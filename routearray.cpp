#include "RouteArray.h"
#include "Exceptions.h"
#include <iostream>

RouteArray::RouteArray() : data(nullptr), size(0), capacity(0) {
    std::cout << "RouteArray: вызван конструктор по умолчанию\n";
}

RouteArray::RouteArray(const RouteArray& other) : data(nullptr), size(0), capacity(0) {
    std::cout << "RouteArray: вызван конструктор копирования\n";
    if (other.size > 0) {
        capacity = other.capacity > 0 ? other.capacity : other.size;
        data = new ROUTE*[capacity];
        for (int i = 0; i < other.size; ++i) {
            data[i] = new ROUTE(*other.data[i]);
            ++size;
        }
    }
}

RouteArray::~RouteArray() {
    clear();
    delete[] data;
    std::cout << "RouteArray: вызван деструктор\n";
}

RouteArray& RouteArray::operator=(const RouteArray& other) {
    if (this != &other) {
        clear();
        delete[] data;
        data = nullptr;
        capacity = 0;
        size = 0;
        if (other.size > 0) {
            capacity = other.capacity > 0 ? other.capacity : other.size;
            data = new ROUTE*[capacity];
            for (int i = 0; i < other.size; ++i) {
                data[i] = new ROUTE(*other.data[i]);
                ++size;
            }
        }
    }
    return *this;
}

int RouteArray::getSize() const { return size; }
bool RouteArray::isEmpty() const { return size == 0; }

void RouteArray::ensureCapacity(int minCapacity) {
    if (minCapacity <= capacity) return;
    int newCap = (capacity == 0) ? 4 : capacity * 2;
    while (newCap < minCapacity) newCap *= 2;
    resize(newCap);
}

void RouteArray::resize(int newCapacity) {
    ROUTE** newData = new ROUTE*[newCapacity];
    for (int i = 0; i < size; ++i) newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void RouteArray::addAt(int index, ROUTE* route) {
    if (index < 0 || index > size)
        throw InvalidIndexException(index, size);
    ensureCapacity(size + 1);
    for (int i = size; i > index; --i)
        data[i] = data[i - 1];
    data[index] = route;
    ++size;
}

void RouteArray::removeAt(int index) {
    if (index < 0 || index >= size)
        throw InvalidIndexException(index, size);
    delete data[index];
    for (int i = index; i < size - 1; ++i)
        data[i] = data[i + 1];
    --size;
}

ROUTE& RouteArray::getAt(int index) {
    if (index < 0 || index >= size)
        throw InvalidIndexException(index, size);
    return *data[index];
}

ROUTE* RouteArray::getPtr(int index) {
    if (index < 0 || index >= size)
        throw InvalidIndexException(index, size);
    return data[index];
}

void RouteArray::sortByNumber() {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - 1 - i; ++j) {
            if (*data[j + 1] < *data[j]) {
                ROUTE* tmp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
        }
    }
}

void RouteArray::clear() {
    for (int i = 0; i < size; ++i)
        delete data[i];
    size = 0;
}

void RouteArray::printRoutesByPoint(const std::string& point) const {
    if (isEmpty()) throw EmptyArrayException();
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (data[i]->getStartPoint() == point || data[i]->getEndPoint() == point) {
            std::cout << *data[i] << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "Маршрутов, начинающихся или заканчивающихся в пункте \""
                  << point << "\", не найдено.\n";
    }
}