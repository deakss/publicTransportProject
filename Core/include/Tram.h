    #pragma once
    #include "PublicTransport.h"
    #include <string>

    using namespace std;

    class Tram : public PublicTransport
    {
    private:
        using PublicTransport::transportType;
        using PublicTransport::route;
        using PublicTransport::passengersInside;

        using PublicTransport::printTransportInfo;
        using PublicTransport::printRemainedCap;
        using PublicTransport::insertPassengers;
        using PublicTransport::setType;
        using PublicTransport::setRoute;
        using PublicTransport::setCapacity;
        using PublicTransport::isRoute;

    protected:
        using PublicTransport::capacity;

    private:
        int carriageCount = 1;

    public:
        Tram(const string& type = "Трамвай", const string& route = "0", int cap = 0, int cars = 1);

        void printTramInfo() const;

        int getCarriageCount() const { return carriageCount; }
        void setCarriageCount(int c) { carriageCount = (c > 0) ? c : 1; }
    };