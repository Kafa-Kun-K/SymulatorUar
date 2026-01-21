#pragma once
#include "generator.h"
#include "prostyuar.h"

#include <QObject>
#include <QTimer>
#include <memory>
#include <vector>

class UARService : public QObject
{
    Q_OBJECT

public:
    explicit UARService(QObject *parent = nullptr);

    void startSymulacji();
    void stopSymulacji();
    void resetSymulacji();
    void setInterwalSymulacji(int ms);

    void ustawParametryARX(const std::vector<double> &A,
                           const std::vector<double> &B,
                           int k,
                           double noiseStd);
    void ustawParametryPID(double k, double ti, double td);
    void ustawOgraniczeniaPID(double min, double max, bool wlaczone, bool antiWindup);
    void ustawParametryOnOff(double uOn, double histereza);

    void dodajSygnalDoKompozycji(std::shared_ptr<KomponentSygnalu> s);
    void usunSygnalZKompozycji(int index);
    void wyczyscKompozycje();

    KompozytSygnalow *pobierzGenerator() { return &generator; }

    void wlaczTrybPID(bool wlaczony);

    double getCzas() const;

    RegulatorPID *pobierzRegulatorPID();
    ModelARX *pobierzModelARX();
    RegulatorOnOff *pobierzRegulatorOnOff();

signals:
    void stanZaktualizowany(double t, double y, double u, double e, double w);

private slots:
    void wykonajKrok();

private:
    QTimer *timer;
    std::unique_ptr<ProstyUAR> uar;

    ModelARX paramARX;
    RegulatorPID paramPID;
    RegulatorOnOff paramOnOff;
    KompozytSygnalow generator;
};
