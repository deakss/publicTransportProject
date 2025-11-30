#include "pch.h"
#include "PublicTransport.h"
#include <iostream>
#include <string>

using namespace std;

//конструкторы
PublicTransport::PublicTransport(string trType, int  rt, int cap)
{
    setType(trType);
    setRoute(rt);
    setCapacity(cap);
}
PublicTransport::PublicTransport(const string& type, const string& route_, int cap) 
{
    setType(type);
    setRoute(route_);
    setCapacity(cap);
}

// интерфейс
void PublicTransport::printTransportInfo() const
{
    cout << "Тип транспорта: " << getType() << endl << "Номер маршрута: " << getRoute() << endl << "Вместимость: " << getCapacity() << endl;
}
void PublicTransport::printRemainedCap() const
{
    cout << "Мест осталось: " << checkRemainingCapacity() << endl;
}
int PublicTransport::getCapacity() const { return capacity; }
const string& PublicTransport::getRoute() const { return route; }
const string& PublicTransport::getType() const { return transportType; }

// действия
void PublicTransport::insertPassengers(int count)
{
    if (checkRemainingCapacity() - count >= 0) { passengersInside += count; }
    else
    {
        int fittedPass = min(count, checkRemainingCapacity());
        passengersInside += checkRemainingCapacity();

        cout << "Из " << count << " пассажиров в транспорт село " << fittedPass << endl;
    }
}

int PublicTransport::checkRemainingCapacity() const { return this->capacity - this->passengersInside; }

// вспомогательные
void PublicTransport::setCapacity(int cap) { capacity = (cap < 0 || cap > 3000) ? 0 : cap; }
void PublicTransport::setRoute(const string& r) { route = r.empty() ? "0" : r; }
void PublicTransport::setRoute(const int& r)
{
    if (r < 0) { route = "0"; }
    else { route = to_string(r); }
}
void PublicTransport::setType(const string& t) { transportType = t.empty() || t == " " ? "не указано" : t; }
bool PublicTransport::isRoute(const string& r) const
{
    return route == r;
}
