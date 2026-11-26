#include "Route.h"
#include "Exceptions.h"
#include <limits>

ROUTE::ROUTE() : RouteBase(), startPoint(""), endPoint("") {
    std::cout << "ROUTE(id=" << id << "): вызван конструктор по умолчанию\n";
}

ROUTE::ROUTE(const std::string& start, const std::string& end, int number)
    : RouteBase(number), startPoint(start), endPoint(end) {
    std::cout << "ROUTE(id=" << id << "): вызван конструктор с параметрами\n";
}

ROUTE::ROUTE(const ROUTE& other) : RouteBase(other), startPoint(other.startPoint), endPoint(other.endPoint) {
    std::cout << "ROUTE(id=" << id << "): вызван конструктор копирования (копия id=" << other.id << ")\n";
}

ROUTE::~ROUTE() {
    std::cout << "ROUTE(id=" << id << "): вызван деструктор\n";
}

const std::string& ROUTE::getStartPoint() const { return startPoint; }
const std::string& ROUTE::getEndPoint() const { return endPoint; }

void ROUTE::setStartPoint(const std::string& s) {
    if (s.empty()) throw InvalidInputException("пункт отправления не может быть пустым");
    startPoint = s;
}

void ROUTE::setEndPoint(const std::string& e) {
    if (e.empty()) throw InvalidInputException("пункт назначения не может быть пустым");
    endPoint = e;
}

void ROUTE::print(std::ostream& os) const {
    RouteBase::print(os);
    os << ": " << startPoint << " -> " << endPoint;
}

void ROUTE::input(std::istream& is) {
    std::string start, end;
    int num;

    std::cout << "  Введите пункт отправления: ";
    if (!std::getline(is >> std::ws, start))
        throw InvalidInputException("не удалось прочитать пункт отправления");
    if (start.empty())
        throw InvalidInputException("пункт отправления не может быть пустым");

    std::cout << "  Введите пункт назначения: ";
    if (!std::getline(is, end))
        throw InvalidInputException("не удалось прочитать пункт назначения");
    if (end.empty())
        throw InvalidInputException("пункт назначения не может быть пустым");

    std::cout << "  Введите номер маршрута (целое положительное число): ";
    if (!(is >> num)) {
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        throw InvalidInputException("номер маршрута должен быть целым числом");
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (num <= 0)
        throw InvalidInputException("номер маршрута должен быть положительным");

    startPoint = start;
    endPoint = end;
    routeNumber = num;
}

bool ROUTE::operator<(const ROUTE& other) const {
    return routeNumber < other.routeNumber;
}

ROUTE& ROUTE::operator=(const ROUTE& other) {
    if (this != &other) {
        routeNumber = other.routeNumber;
        startPoint = other.startPoint;
        endPoint = other.endPoint;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const ROUTE& obj) {
    obj.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, ROUTE& obj) {
    obj.input(is);
    return is;
}