#include "modelarx.h"

using namespace std;

double ModelARX::saturate(double value, double minVal, double maxVal)
{
    if (value > maxVal)
        return maxVal;
    if (value < minVal)
        return minVal;
    return value;
}

double ModelARX::symuluj(double new_u)
{
    if (ograniczeniaWlaczone)
        new_u = saturate(new_u, limitMinU, limitMaxU);

    set_u(new_u);
    aktualizuj_u();

    double suma_bu = 0.0, suma_ay = 0.0;

    for (size_t i = 0; i < vec_B.size(); ++i)
        suma_bu += vec_B[i] * buf_u[i];

    for (size_t i = 0; i < vec_A.size(); ++i)
        suma_ay += vec_A[i] * buf_y[i];

    y = suma_bu - suma_ay + zaklocaj();

    if (ograniczeniaWlaczone)
        y = saturate(y, limitMinY, limitMaxY);

    aktualizuj_y();
    return y;
}

double ModelARX::zaklocaj()
{
    if (zaklocenia) {
        random_device srng;
        mt19937 rng(srng());
        normal_distribution<double> gausDist(0.0, odchylenieStandard);
        return gausDist(rng);
    }
    return 0.0;
}

void ModelARX::set_k(int new_k)
{
    assert(new_k > 0 && "Opóźnienie transportowe musi być dodatnie!");
    if (new_k == k)
        return;

    if (new_k > k)
        for (int i = 0; i < (new_k - k); i++)
            buf_k.push_back(0);
    else
        for (int i = 0; i < abs(new_k - k); i++)
            buf_k.pop_back();

    k = new_k;
}

void ModelARX::set_vectA(vector<double> new_vec)
{
    assert(new_vec.size() >= 1 && "Wielomian A musi mieć co najmniej 1 współczynnik!");
    vec_A = new_vec;
    buf_y.resize(new_vec.size(), 0.0);
}

void ModelARX::set_vectB(vector<double> new_vec)
{
    assert(new_vec.size() >= 1 && "Wielomian B musi mieć co najmniej 1 współczynnik!");
    vec_B = new_vec;
    buf_u.resize(new_vec.size(), 0.0);
}

void ModelARX::aktualizuj_u()
{
    buf_u.push_front(buf_k.back());
    buf_u.pop_back();

    buf_k.push_front(u);
    buf_k.pop_back();
}

void ModelARX::aktualizuj_y()
{
    buf_y.push_front(y);
    buf_y.pop_back();
}

ModelARX::ModelARX(vector<double> A, vector<double> B, int new_k, double new_u)
{
    set_vectA(A);
    set_vectB(B);
    set_k(new_k);
    set_u(new_u);

    buf_y.assign(A.size(), 0.0);
    buf_u.assign(B.size(), 0.0);
    buf_k.assign(new_k, 0.0);

    y = 0.0;
    zaklocenia = false;
    ograniczeniaWlaczone = false;
    odchylenieStandard = 0.0;
}

void ModelARX::wyczysc()
{
    for (auto &val : buf_k)
        val = 0.0;
    for (auto &val : buf_u)
        val = 0.0;
    for (auto &val : buf_y)
        val = 0.0;
    u = 0.0;
    y = 0.0;
}

void ModelARX::set_zaklocenia(bool var)
{
    zaklocenia = var;
}

bool ModelARX::get_zaklocenie() const
{
    return zaklocenia;
}

void ModelARX::set_odchylenie(double var)
{
    assert(var >= 0.0 && "Odchylenie standardowe musi być nieujemne!");
    if (var == 0.0)
        set_zaklocenia(false);
    else
        set_zaklocenia(true);
    odchylenieStandard = var;
}

double ModelARX::get_odchylenieStandard() const
{
    return odchylenieStandard;
}

void ModelARX::setLimityU(double minVal, double maxVal)
{
    limitMinU = minVal;
    limitMaxU = maxVal;
}

void ModelARX::setLimityY(double minVal, double maxVal)
{
    limitMinY = minVal;
    limitMaxY = maxVal;
}
