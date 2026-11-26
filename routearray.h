#ifndef ROUTEARRAY_H
#define ROUTEARRAY_H

#include "Route.h"

class RouteArray {
private:
    ROUTE** data;
    int size;
    int capacity;

    void ensureCapacity(int minCapacity);
    void resize(int newCapacity);

public:
    RouteArray();
    RouteArray(const RouteArray& other);
    ~RouteArray();
    RouteArray& operator=(const RouteArray& other);

    int getSize() const;
    bool isEmpty() const;

    void addAt(int index, ROUTE* route);
    void removeAt(int index);
    ROUTE& getAt(int index);
    ROUTE* getPtr(int index);

    void sortByNumber();
    void clear();
    void printRoutesByPoint(const std::string& point) const;
};

#endif