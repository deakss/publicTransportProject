#pragma once

using namespace std;

class ElectricVehicle
{
protected:
    int batteryRangeKm = 0;

public:
    ElectricVehicle(int rangeKm = 0) : batteryRangeKm(rangeKm) {}
    void setBatteryRange(int km) { batteryRangeKm = km; }
    int getBatteryRange() const { return batteryRangeKm; }
};
