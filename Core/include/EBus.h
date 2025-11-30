#pragma once
#include "Bus.h"
#include "ElectricVehicle.h"

using namespace std;

class EBus : public Bus, public ElectricVehicle
{
public:
    EBus(const string& type = "Ёлектробус", const string& route = "0", int cap = 0, int doors = 2, int rangeKm = 0)
        : Bus(type, route, cap, doors), ElectricVehicle(rangeKm) {
    }

    void printTransportInfo() const override;
};
