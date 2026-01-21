#include "generator.h"

#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SygnalStala::SygnalStala(double s)
    : stala(s)
{}

double SygnalStala::pobierzWartosc(double t) const
{
    (void) t;
    return stala;
}

QString SygnalStala::opis() const
{
    return QString("Stała: %1").arg(stala);
}

QJsonObject SygnalStala::toJSON() const
{
    QJsonObject json;
    json["typ"] = "stala";
    json["S"] = stala;
    return json;
}

SygnalSinus::SygnalSinus(double amp, double okres, double stala)
    : A(amp)
    , T(okres)
    , S(stala)
{}

double SygnalSinus::pobierzWartosc(double t) const
{
    if (T <= 0.0001)
        return S;
    return A * std::sin(2 * M_PI * (fmod(t, T) / T)) + S;
}

QString SygnalSinus::opis() const
{
    return QString("Sinus: A=%1, T=%2, S=%3").arg(A).arg(T).arg(S);
}

QJsonObject SygnalSinus::toJSON() const
{
    QJsonObject json;
    json["typ"] = "sinus";
    json["A"] = A;
    json["T"] = T;
    json["S"] = S;
    return json;
}

SygnalProstokat::SygnalProstokat(double amp, double okres, double wyp, double stala)
    : A(amp)
    , T(okres)
    , p(wyp)
    , S(stala)
{}

double SygnalProstokat::pobierzWartosc(double t) const
{
    if (T <= 0.0001)
        return S;
    double faza = fmod(t, T);
    return (faza < p * T) ? (A + S) : S;
}

QString SygnalProstokat::opis() const
{
    return QString("Prostokąt: A=%1, T=%2, p=%3, S=%4").arg(A).arg(T).arg(p).arg(S);
}

QJsonObject SygnalProstokat::toJSON() const
{
    QJsonObject json;
    json["typ"] = "prostokat";
    json["A"] = A;
    json["T"] = T;
    json["p"] = p;
    json["S"] = S;
    return json;
}

double KompozytSygnalow::pobierzWartosc(double t) const
{
    double suma = 0.0;
    for (const auto &s : skladniki) {
        if (s) {
            suma += s->pobierzWartosc(t);
        }
    }
    return suma;
}

QString KompozytSygnalow::opis() const
{
    return "Kompozyt (Suma sygnałów)";
}

QJsonObject KompozytSygnalow::toJSON() const
{
    return QJsonObject();
}

void KompozytSygnalow::dodaj(std::shared_ptr<KomponentSygnalu> skladnik)
{
    if (skladnik) {
        skladniki.push_back(skladnik);
    }
}

void KompozytSygnalow::usun(int index)
{
    if (index >= 0 && index < static_cast<int>(skladniki.size())) {
        skladniki.erase(skladniki.begin() + index);
    }
}

void KompozytSygnalow::wyczysc()
{
    skladniki.clear();
}

int KompozytSygnalow::rozmiar() const
{
    return static_cast<int>(skladniki.size());
}

const std::vector<std::shared_ptr<KomponentSygnalu>> &KompozytSygnalow::getSkladniki() const
{
    return skladniki;
}
