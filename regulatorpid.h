#pragma once
#include <stdexcept>

class RegulatorPID
{
public:
    enum class LiczCalk { Wew, Zew };

private:
    double k = 0.0;
    double Ti = 0.0;
    double Td = 0.0;

    double sumaEi = 0.0;
    double poprzedniEi = 0.0;
    double u = 0.0;

    double P = 0.0, I = 0.0, D = 0.0;
    LiczCalk trybCalkowania = LiczCalk::Wew;

    double minU = -10.0;
    double maxU = 10.0;
    bool nasycenieWlaczone = false;
    bool antiWindupWlaczony = false;

public:
    RegulatorPID() = default;
    RegulatorPID(double k_, double Ti_ = 0, double Td_ = 0);

    double symuluj(double ei);

    void setK(double nowyK);
    void setStalaCalk(double nowyTi);
    void setTd(double nowyTd);
    void setLiczCalk(LiczCalk tryb);

    void setOgraniczenia(double min, double max);
    void wlaczNasycenie(bool wlacz);
    void wlaczAntiWindup(bool wlacz);

    double getK() const;
    double getTi() const;
    double getTd() const;

    double getP() const;
    double getI() const;
    double getD() const;
    double get_u() const;

    LiczCalk getLiczCalk() const;

    void resetI();
    void resetD();
    void reset();
};
