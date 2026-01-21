#include "regulatoronoff.h"

RegulatorOnOff::RegulatorOnOff(double uON, double hist)
{
    assert(hist >= 0 && "Histereza musi być nieujemna!");
    this->uON = uON;
    this->hist = hist;
    this->u = 0.0;
    this->stanON = false;
}

double RegulatorOnOff::symuluj(double e)
{
    if (e > hist)
        stanON = true;
    else if (e < -hist)
        stanON = false;

    u = stanON ? uON : 0.0;
    return u;
}
