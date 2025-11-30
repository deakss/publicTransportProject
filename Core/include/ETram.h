#pragma once
#include "Tram.h"
#include "ElectricVehicle.h"
#include <iostream>

using namespace std;

class ETram : public Tram, public ElectricVehicle
{
public:
    ETram(const string& type = "Автономный трамвай", const string& route = "0", int cap = 0, int cars = 1, int rangeKm = 0)
        : Tram(type, route, cap, cars), ElectricVehicle(rangeKm)
    {
    }

    void setCapacityFromDerived(int newCap)
    {
        // ETram как наследник Tram имеет доступ к protected capacity,
        // поэтому может изменять это поле напрямую.
        capacity = (newCap < 0 || newCap > 3000) ? capacity : newCap;
    }

    int getBatteryRangeKm() const { return getBatteryRange(); }

    void printETramInfo() const
    {
        Tram::printTramInfo();
        cout << "Запас хода (км): " << getBatteryRange() << endl;
    }
};
