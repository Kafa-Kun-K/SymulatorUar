#pragma once
#include <QJsonObject>
#include <QString>
#include <memory>
#include <vector>

class KomponentSygnalu
{
public:
    virtual ~KomponentSygnalu() = default;
    virtual double pobierzWartosc(double t) const = 0;
    virtual QString opis() const = 0;
    virtual QJsonObject toJSON() const = 0;
};

class SygnalStala : public KomponentSygnalu
{
private:
    double stala;

public:
    SygnalStala(double s);
    double pobierzWartosc(double t) const override;
    QString opis() const override;
    QJsonObject toJSON() const override;
};

class SygnalSinus : public KomponentSygnalu
{
private:
    double A, T, S;

public:
    SygnalSinus(double amp, double okres, double stala);
    double pobierzWartosc(double t) const override;
    QString opis() const override;
    QJsonObject toJSON() const override;
};

class SygnalProstokat : public KomponentSygnalu
{
private:
    double A, T, p, S;

public:
    SygnalProstokat(double amp, double okres, double wyp, double stala);
    double pobierzWartosc(double t) const override;
    QString opis() const override;
    QJsonObject toJSON() const override;
};

class KompozytSygnalow : public KomponentSygnalu
{
private:
    std::vector<std::shared_ptr<KomponentSygnalu>> skladniki;

public:
    KompozytSygnalow() = default;

    double pobierzWartosc(double t) const override;
    QString opis() const override;
    QJsonObject toJSON() const override;

    void dodaj(std::shared_ptr<KomponentSygnalu> skladnik);
    void usun(int index);
    void wyczysc();

    int rozmiar() const;
    const std::vector<std::shared_ptr<KomponentSygnalu>> &getSkladniki() const;
};
