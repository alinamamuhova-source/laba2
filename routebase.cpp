#include "RouteBase.h"
#include "Exceptions.h"
#include <limits>

int RouteBase::nextId = 1;

RouteBase::RouteBase() : routeNumber(0), id(nextId++) {
    std::cout << "RouteBase(id=" << id << "): вызван конструктор по умолчанию\n";
}

RouteBase::RouteBase(int number) : routeNumber(number), id(nextId++) {
    std::cout << "RouteBase(id=" << id << "): вызван конструктор с параметрами (номер=" << number << ")\n";
}

RouteBase::RouteBase(const RouteBase& other) : routeNumber(other.routeNumber), id(nextId++) {
    std::cout << "RouteBase(id=" << id << "): вызван конструктор копирования (копия id=" << other.id << ")\n";
}

RouteBase::~RouteBase() {
    std::cout << "RouteBase(id=" << id << "): вызван деструктор\n";
}

int RouteBase::getRouteNumber() const { return routeNumber; }

void RouteBase::setRouteNumber(int number) {
    if (number <= 0) throw InvalidInputException("номер маршрута должен быть положительным");
    routeNumber = number;
}

int RouteBase::getId() const { return id; }

void RouteBase::print(std::ostream& os) const {
    os << "Маршрут №" << routeNumber;
}

void RouteBase::input(std::istream& is) {
    std::cout << "  Введите номер маршрута: ";
    int num;
    if (!(is >> num)) {
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException("номер маршрута должен быть целым числом");
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    setRouteNumber(num);
}

std::ostream& operator<<(std::ostream& os, const RouteBase& obj) {
    obj.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, RouteBase& obj) {
    obj.input(is);
    return is;
}