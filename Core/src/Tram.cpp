#include "pch.h"
#include "PublicTransport.h"
#include "Tram.h"
#include <iostream>
#include <string>

using namespace std;

Tram::Tram(const string& type, const string& route, int cap, int cars)
    : PublicTransport(type, route, cap), carriageCount(cars)
{
}

void Tram::printTramInfo() const
{
    PublicTransport::printTransportInfo();
    cout << "Кол-во вагонов: " << carriageCount << endl;
}
