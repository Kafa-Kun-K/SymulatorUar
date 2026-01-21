#include "prostyuar.h"

ProstyUAR::ProstyUAR(const ModelARX &model, const RegulatorPID &pid_)
    : ARX(model)
    , pid(pid_)
    , trybPID(true)
    , czas(0.0)
    , Tp(1.0)
    , stanSymulacji(false)
    , y(0.0)
    , u(0.0)
    , e(0.0)
{
    ARX.wyczysc();
    pid.reset();
    y = ARX.get_y();
}

ProstyUAR::ProstyUAR(const ModelARX &model, const RegulatorOnOff &onoff_)
    : ARX(model)
    , onoff(onoff_)
    , trybPID(false)
    , czas(0.0)
    , Tp(1.0)
    , stanSymulacji(false)
    , y(0.0)
    , u(0.0)
    , e(0.0)
{
    ARX.wyczysc();
    y = ARX.get_y();
}

double ProstyUAR::symuluj(double wartoscZadana)
{
    e = wartoscZadana - y;

    if (trybPID)
        u = pid.symuluj(e);
    else
        u = onoff.symuluj(e);

    y = ARX.symuluj(u);
    czas += Tp;
    return y;
}

void ProstyUAR::setTrybPID(bool active)
{
    trybPID = active;
}

void ProstyUAR::start()
{
    stanSymulacji = true;
}

void ProstyUAR::stop()
{
    stanSymulacji = false;
}

void ProstyUAR::reset()
{
    czas = 0.0;
    y = 0.0;
    u = 0.0;
    e = 0.0;

    ARX.wyczysc();

    if (trybPID)
        pid.reset();
}

void ProstyUAR::setTp(double nowyCzas)
{
    if (nowyCzas > 0.0)
        Tp = nowyCzas;
}

bool ProstyUAR::getStan() const
{
    return stanSymulacji;
}

double ProstyUAR::getCzas() const
{
    return czas;
}

double ProstyUAR::getY() const
{
    return y;
}

double ProstyUAR::getU() const
{
    return u;
}

double ProstyUAR::getE() const
{
    return e;
}

ModelARX *ProstyUAR::getARX()
{
    return &ARX;
}

RegulatorPID *ProstyUAR::getPID()
{
    return &pid;
}

RegulatorOnOff *ProstyUAR::getOnOff()
{
    return &onoff;
}
