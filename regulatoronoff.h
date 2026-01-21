#pragma once
#include <cassert>

class RegulatorOnOff
{
private:
    double uON;
    double hist;
    double u;
    bool stanON;

public:
    RegulatorOnOff()
        : uON(1.0)
        , hist(0.1)
        , u(0.0)
        , stanON(false)
    {}

    RegulatorOnOff(double uON, double hist);
    double symuluj(double e);

    void setUOn(double newUOn) { uON = newUOn; }
    void setHist(double newHist) { hist = newHist; }
    double getU() const { return u; }
};
