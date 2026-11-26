#ifndef ROUTE_H
#define ROUTE_H

#include "RouteBase.h"
#include <string>

class ROUTE : public RouteBase {
private:
    std::string startPoint;
    std::string endPoint;
public:
    ROUTE();
    ROUTE(const std::string& start, const std::string& end, int number);
    ROUTE(const ROUTE& other);
    virtual ~ROUTE();

    const std::string& getStartPoint() const;
    const std::string& getEndPoint() const;
    void setStartPoint(const std::string& s);
    void setEndPoint(const std::string& e);

    virtual void print(std::ostream& os) const override;
    virtual void input(std::istream& is) override;

    bool operator<(const ROUTE& other) const;
    ROUTE& operator=(const ROUTE& other);

    friend std::ostream& operator<<(std::ostream& os, const ROUTE& obj);
    friend std::istream& operator>>(std::istream& is, ROUTE& obj);
};

#endif