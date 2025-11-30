#include "pch.h"
#include "PublicTransport.h"
#include "Bus.h"
#include "Bus.cpp"
#include "ElectricVehicle.h"
#include "EBus.h"
#include <iostream>
#include <string>

using namespace std;

void EBus::printTransportInfo() const
{
    Bus::printTransportInfo();
    cout << "Запас хода (км): " << batteryRangeKm << endl;
}