#include "regulatorpid.h"

RegulatorPID::RegulatorPID(double k_, double Ti_, double Td_)
    : k(k_)
    , Ti(Ti_)
    , Td(Td_)
{}

double RegulatorPID::symuluj(double ei)
{
    P = k * ei;

    if (Td > 0.0)
        D = Td * (ei - poprzedniEi);
    else
        D = 0.0;

    bool zamrozCalke = false;
    if (antiWindupWlaczony && nasycenieWlaczone) {
        if (u >= maxU && ei > 0)
            zamrozCalke = true;
        else if (u <= minU && ei < 0)
            zamrozCalke = true;
    }

    if (Ti > 0.0 && !zamrozCalke) {
        if (trybCalkowania == LiczCalk::Wew) {
            sumaEi += ei / Ti;
            I = sumaEi;
        } else {
            sumaEi += ei;
            I = sumaEi / Ti;
        }
    } else if (Ti <= 0.0)
        I = 0.0;
    poprzedniEi = ei;

    double u_raw = P + I + D;

    if (nasycenieWlaczone) {
        if (u_raw > maxU)
            u = maxU;
        else if (u_raw < minU)
            u = minU;
        else
            u = u_raw;
    } else {
        u = u_raw;
    }

    return u;
}

void RegulatorPID::setK(double nowyK)
{
    if (nowyK < 0)
        throw std::invalid_argument("K<0");
    k = nowyK;
}
void RegulatorPID::setStalaCalk(double nowyTi)
{
    if (nowyTi < 0)
        throw std::invalid_argument("Ti<0");
    Ti = nowyTi;
}
void RegulatorPID::setTd(double nowyTd)
{
    if (nowyTd < 0)
        throw std::invalid_argument("Td<0");
    Td = nowyTd;
}

void RegulatorPID::setLiczCalk(LiczCalk tryb)
{
    if (tryb == trybCalkowania)
        return;
    if (trybCalkowania == LiczCalk::Wew && tryb == LiczCalk::Zew)
        sumaEi = sumaEi * Ti;
    else if (trybCalkowania == LiczCalk::Zew && tryb == LiczCalk::Wew)
        sumaEi = (Ti != 0.0) ? sumaEi / Ti : 0.0;
    trybCalkowania = tryb;
}

void RegulatorPID::setOgraniczenia(double min, double max)
{
    minU = min;
    maxU = max;
}
void RegulatorPID::wlaczNasycenie(bool wlacz)
{
    nasycenieWlaczone = wlacz;
}
void RegulatorPID::wlaczAntiWindup(bool wlacz)
{
    antiWindupWlaczony = wlacz;
}

double RegulatorPID::getK() const
{
    return k;
}
double RegulatorPID::getTi() const
{
    return Ti;
}
double RegulatorPID::getTd() const
{
    return Td;
}
double RegulatorPID::getP() const
{
    return P;
}
double RegulatorPID::getI() const
{
    return I;
}
double RegulatorPID::getD() const
{
    return D;
}
double RegulatorPID::get_u() const
{
    return u;
}
RegulatorPID::LiczCalk RegulatorPID::getLiczCalk() const
{
    return trybCalkowania;
}

void RegulatorPID::resetI()
{
    sumaEi = 0.0;
    I = 0.0;
}
void RegulatorPID::resetD()
{
    poprzedniEi = 0.0;
    D = 0.0;
}
void RegulatorPID::reset()
{
    resetI();
    resetD();
    u = 0.0;
    P = I = D = 0.0;
}
