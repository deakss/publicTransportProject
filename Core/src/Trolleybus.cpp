#include "pch.h"
#include "PublicTransport.h"
#include "Trolleybus.h"
#include <iostream>
#include <string>

using namespace std;

Trolleybus::Trolleybus(const string& type, const string& route, int cap, int doors, bool psu)
    : Bus(type, route, cap, doors), pprs(psu) {
}

void Trolleybus::printTransportInfo() const
{
    Bus::printTransportInfo();
    if (pprs == true) { cout << "Есть система ПШУ: да " << endl; }
    else { cout << "Есть система ПШУ: нет" << endl; }
}

void Trolleybus::setPPRS(bool psu) { this->pprs = psu; }