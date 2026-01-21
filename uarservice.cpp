#include "uarservice.h"

UARService::UARService(QObject *parent)
    : QObject(parent)
    , paramARX({-0.4, 0.0, 0.0}, {0.6, 0.0, 0.0}, 1)
    , paramPID(1.0, 5.0, 0.0)
    , paramOnOff(1.0, 0.1)
{
    uar = std::make_unique<ProstyUAR>(paramARX, paramPID);

    generator.dodaj(std::make_shared<SygnalProstokat>(1.0, 20.0, 0.5, 0.0));

    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &UARService::wykonajKrok);
    timer->setInterval(200);
    uar->setTp(0.2);
}

void UARService::startSymulacji()
{
    uar->start();
    timer->start();
}

void UARService::stopSymulacji()
{
    uar->stop();
    timer->stop();
}

void UARService::resetSymulacji()
{
    stopSymulacji();
    uar->reset();
    emit stanZaktualizowany(0, 0, 0, 0, 0);
}

void UARService::setInterwalSymulacji(int ms)
{
    timer->setInterval(ms);
    double tp_sekundy = static_cast<double>(ms) / 1000.0;
    if (uar) {
        uar->setTp(tp_sekundy);
    }
}

void UARService::wykonajKrok()
{
    double t = uar->getCzas();
    double zadana = generator.pobierzWartosc(t);
    double y = uar->symuluj(zadana);

    emit stanZaktualizowany(t, y, uar->getU(), uar->getE(), zadana);
}

void UARService::ustawParametryARX(const std::vector<double> &A,
                                   const std::vector<double> &B,
                                   int k,
                                   double noiseStd)
{
    if (ModelARX *arx = uar->getARX()) {
        arx->set_vectA(A);
        arx->set_vectB(B);
        arx->set_k(k);
        arx->set_odchylenie(noiseStd);
    }
    paramARX.set_vectA(A);
    paramARX.set_vectB(B);
    paramARX.set_k(k);
    paramARX.set_odchylenie(noiseStd);
}

void UARService::ustawParametryPID(double k, double ti, double td)
{
    if (RegulatorPID *pid = uar->getPID()) {
        pid->setK(k);
        pid->setStalaCalk(ti);
        pid->setTd(td);
    }
    paramPID.setK(k);
    paramPID.setStalaCalk(ti);
    paramPID.setTd(td);
}

void UARService::ustawOgraniczeniaPID(double min, double max, bool wlaczone, bool antiWindup)
{
    if (RegulatorPID *pid = uar->getPID()) {
        pid->setOgraniczenia(min, max);
        pid->wlaczNasycenie(wlaczone);
        pid->wlaczAntiWindup(antiWindup);
    }
    paramPID.setOgraniczenia(min, max);
    paramPID.wlaczNasycenie(wlaczone);
    paramPID.wlaczAntiWindup(antiWindup);
}

void UARService::ustawParametryOnOff(double uOn, double histereza)
{
    if (RegulatorOnOff *onoff = uar->getOnOff()) {
        onoff->setUOn(uOn);
        onoff->setHist(histereza);
    }
    paramOnOff.setUOn(uOn);
    paramOnOff.setHist(histereza);
}

void UARService::dodajSygnalDoKompozycji(std::shared_ptr<KomponentSygnalu> s)
{
    generator.dodaj(s);
}

void UARService::usunSygnalZKompozycji(int index)
{
    generator.usun(index);
}

void UARService::wyczyscKompozycje()
{
    generator.wyczysc();
}

void UARService::wlaczTrybPID(bool wlaczony)
{
    if (uar) {
        uar->setTrybPID(wlaczony);
    }
}

double UARService::getCzas() const
{
    if (uar)
        return uar->getCzas();
    return 0.0;
}

RegulatorPID *UARService::pobierzRegulatorPID()
{
    if (uar)
        return uar->getPID();
    return nullptr;
}

ModelARX *UARService::pobierzModelARX()
{
    if (uar)
        return uar->getARX();
    return nullptr;
}

RegulatorOnOff *UARService::pobierzRegulatorOnOff()
{
    if (uar)
        return uar->getOnOff();
    return nullptr;
}
