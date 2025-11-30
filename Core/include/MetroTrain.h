#pragma once
#include "PublicTransport.h"
#include <string>

using namespace std;

class MetroTrain : public PublicTransport
{
private:
	int carCount = 4;

public:
	MetroTrain(const string& route = "0", int cap = 0, int cars = 4);

	void printTransportInfo() const override;

	void setCarCount(int c);
	int getCarCount() const;
};
