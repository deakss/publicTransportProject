#pragma once
#include <string>

using namespace std;

class PublicTransport
{
protected:
    string transportType;
    string route;
    int capacity = 0;
    int passengersInside = 0;

public:
    //конструкторы
    PublicTransport(string trType, int  rt, int cap);
    PublicTransport(const string& type = "не указано",
        const string& route_ = "0",
        int cap = 0);
    virtual ~PublicTransport() = default;

    // интерфейс
    virtual void printTransportInfo() const;
    virtual void printRemainedCap() const;
    int getCapacity() const;
    const string& getRoute() const;
    const string& getType() const;

    // действия
    virtual void insertPassengers(int count);
    int checkRemainingCapacity() const;

    // вспомогательные
    void setCapacity(int cap);
    void setRoute(const string& r);
    void setRoute(const int& r);
    void setType(const string& t);
    bool isRoute(const string& r) const;
};
