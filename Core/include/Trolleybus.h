#pragma once
#include "Bus.h"

using namespace std;

class Trolleybus : public Bus
{
private:
    bool pprs; // уникальное поле

public:
    Trolleybus(const string& type = "Троллейбус", const string& route = "0", int cap = 0, int doors = 2, bool psu = 0);

    void printTransportInfo() const override;
    void setPPRS(bool tf);
    int havePPRS() const { return this->pprs; }
};
