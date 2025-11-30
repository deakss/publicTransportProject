#pragma once
#include "PublicTransport.h"

using namespace std;

class Bus : public PublicTransport
{
private:
    int doorCount = 2; // уникальное поле

public:
    Bus(const string& type = "Автобус",
        const string& route = "0",
        int cap = 0, int doors = 2);

    void printTransportInfo() const override;
    void setDoorCount(int d);
    int getDoorCount() const { return doorCount; }
};
