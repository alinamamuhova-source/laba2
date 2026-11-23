#ifndef ROUTEBASE_H
#define ROUTEBASE_H

#include <iostream>

class RouteBase {
protected:
    int routeNumber;
    int id;
    static int nextId;
public:
    RouteBase();
    explicit RouteBase(int number);
    RouteBase(const RouteBase& other);
    virtual ~RouteBase();

    int getRouteNumber() const;
    void setRouteNumber(int number);
    int getId() const;

    virtual void print(std::ostream& os) const;
    virtual void input(std::istream& is);

    friend std::ostream& operator<<(std::ostream& os, const RouteBase& obj);
    friend std::istream& operator>>(std::istream& is, RouteBase& obj);
};

#endif