#include "pch.h"
#include "PublicTransport.h"
#include "MetroTrain.h"
#include <iostream>
#include <string>

using namespace std;

MetroTrain::MetroTrain(const string& route, int cap, int cars)
	: PublicTransport("Поезд метро", route, cap),
	carCount((cars > 0 && cars <= 20) ? cars : 2) {
}

void MetroTrain::printTransportInfo() const
{
	PublicTransport::printTransportInfo();
	cout << "Кол-во вагонов: " << carCount << endl;
}

void MetroTrain::setCarCount(int c)
{
	carCount = (c > 0 && c <= 20) ? c : 2;
}

int MetroTrain::getCarCount() const
{
	return carCount;
}
