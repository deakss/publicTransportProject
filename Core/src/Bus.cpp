#include "pch.h"
#include "PublicTransport.h"
#include "Bus.h"
#include <iostream>
#include <string>

using namespace std;

Bus::Bus(const string& type, const string& route, int cap, int doors)
    : PublicTransport(type, route, cap), doorCount(doors) {}

void Bus::printTransportInfo() const
{
    PublicTransport::printTransportInfo();
    cout << "Кол-во дверей: " << doorCount << endl;
}

void Bus::setDoorCount(int d)
{
   doorCount = (d > 0 && d < 10) ? d : 2;
}