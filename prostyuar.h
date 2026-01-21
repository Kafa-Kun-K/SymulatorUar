#pragma once
#include "modelarx.h"
#include "regulatoronoff.h"
#include "regulatorpid.h"

#include <stdexcept>

class ProstyUAR
{
private:
    ModelARX ARX;
    RegulatorPID pid;
    RegulatorOnOff onoff;

    bool trybPID;
    double czas;
    double Tp;
    bool stanSymulacji;
    double y;
    double u;
    double e;

public:
    ProstyUAR(const ModelARX &model, const RegulatorPID &pid_);
    ProstyUAR(const ModelARX &model, const RegulatorOnOff &onoff_);

    double symuluj(double wartoscZadana);

    void setTrybPID(bool active);
    void start();
    void stop();
    void reset();
    void setTp(double nowyCzas);

    bool getStan() const;
    double getCzas() const;
    double getY() const;
    double getU() const;
    double getE() const;

    ModelARX *getARX();
    RegulatorPID *getPID();
    RegulatorOnOff *getOnOff();
};
