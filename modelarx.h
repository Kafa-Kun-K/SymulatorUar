#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include <cassert>
#include <deque>
#include <random>
#include <vector>

class ModelARX
{
private:
    std::deque<double> buf_u;
    std::deque<double> buf_y;
    std::deque<double> buf_k;

    std::vector<double> vec_A;
    std::vector<double> vec_B;

    double u = 0;
    double y = 0;
    int k = 0;

    bool zaklocenia = true;
    double odchylenieStandard = 0.001;

    double limitMinU = -10.0;
    double limitMaxU = 10.0;
    double limitMinY = -10.0;
    double limitMaxY = 10.0;
    bool ograniczeniaWlaczone = true;

    double saturate(double value, double minVal, double maxVal);

public:
    double symuluj(double new_u);
    double zaklocaj();

    void set_u(double new_u) { u = new_u; }
    void set_zaklocenia(bool var);
    void set_k(int new_k);
    void set_odchylenie(double var);

    void set_vectA(std::vector<double> new_vec);
    void set_vectB(std::vector<double> new_vec);

    void aktualizuj_u();
    void aktualizuj_y();

    int get_k() const { return k; }
    double get_u() const { return u; }
    double get_y() const { return y; }
    bool get_zaklocenie() const;
    double get_odchylenieStandard() const;

    std::vector<double> get_A() const { return vec_A; }
    std::vector<double> get_B() const { return vec_B; }

    void setOgraniczenia(bool stan) { ograniczeniaWlaczone = stan; }
    bool getOgraniczenia() const { return ograniczeniaWlaczone; }

    void setLimityU(double minVal, double maxVal);
    void setLimityY(double minVal, double maxVal);
    double getLimitMinU() const { return limitMinU; }
    double getLimitMaxU() const { return limitMaxU; }
    double getLimitMinY() const { return limitMinY; }
    double getLimitMaxY() const { return limitMaxY; }

    ModelARX(std::vector<double> A, std::vector<double> B, int new_k = 1, double new_u = 0);
    ~ModelARX() {}

    void wyczysc();
};
