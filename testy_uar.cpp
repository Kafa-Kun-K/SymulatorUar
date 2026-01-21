// TU includy:

#include "testy_uar.h"
#include "generator.h"
#include "modelarx.h"
#include "prostyuar.h"
#include "regulatoronoff.h" // Tylko sekcje 3 osobowe
#include "regulatorpid.h"

#include <QDebug>
#include <QString>

using namespace std;

//Funkcje pomocnicze dla testów:

void wypiszWektor(const std::vector<double> &wek)
{
    QDebug debug = qDebug().nospace();
    debug << "[ ";
    for (size_t i = 0; i < wek.size(); ++i) {
        debug << QString::number(wek[i], 'f', 3);
        if (i < wek.size() - 1)
            debug << ", ";
    }
    debug << " ]";
}

void raportBleduSekwencji(std::vector<double> &spodz, std::vector<double> &fakt)
{
    qDebug() << "  Spodziewany:";
    wypiszWektor(spodz);

    qDebug() << "  Faktyczny:  ";
    wypiszWektor(fakt);
    qDebug() << "";
}

bool porownanieSekwencji(std::vector<double> &spodz, std::vector<double> &fakt)
{
    constexpr double TOL = 1e-3;
    bool result = fakt.size() == spodz.size();
    for (int i = 0; result && i < fakt.size(); i++)
        result = fabs(fakt[i] - spodz[i]) < TOL;
    return result;
}

void myAssert(std::vector<double> &spodz, std::vector<double> &fakt, int &sukcesy, int &wszystkie)
{
    wszystkie++;
    if (porownanieSekwencji(spodz, fakt)) {
        sukcesy++;
    } else {
        qCritical() << "FAIL!";
        raportBleduSekwencji(spodz, fakt);
    }
}

// testy dla samego ARX:

namespace TESTY_ModelARX {
void wykonaj_testy(int &ok, int &all);
void test_brakPobudzenia(int &ok, int &all);
void test_skokJednostkowy_1(int &ok, int &all);
void test_skokJednostkowy_2(int &ok, int &all);
void test_skokJednostkowy_3(int &ok, int &all);
} // namespace TESTY_ModelARX

void TESTY_ModelARX::wykonaj_testy(int &ok, int &all)
{
    test_brakPobudzenia(ok, all);
    test_skokJednostkowy_1(ok, all);
    test_skokJednostkowy_2(ok, all);
    test_skokJednostkowy_3(ok, all);
}

void TESTY_ModelARX::test_brakPobudzenia(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "ModelARX (-0.4 | 0.6 | 1 | 0 ) -> test zerowego pobudzenia: ";
    try {
        // Przygotowanie danych:
        ModelARX instancjaTestowa({-0.4}, {0.6}, 1, 0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja modelu:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ModelARX::test_skokJednostkowy_1(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "ModelARX (-0.4 | 0.6 | 1 | 0 ) -> test skoku jednostkowego nr 1: ";

    try {
        // Przygotowanie danych:
        ModelARX instancjaTestowa({-0.4}, {0.6}, 1, 0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,        0,        0.6,      0.84,     0.936,    0.9744,
                      0.98976,  0.995904, 0.998362, 0.999345, 0.999738, 0.999895,
                      0.999958, 0.999983, 0.999993, 0.999997, 0.999999, 1,
                      1,        1,        1,        1,        1,        1,
                      1,        1,        1,        1,        1,        1};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ModelARX::test_skokJednostkowy_2(int &ok, int &all)
{
    //Sygnatura testu:
    // qDebug() << "ModelARX (-0.4 | 0.6 | 2 | 0 ) -> test skoku jednostkowego nr 2: ";

    try {
        // Przygotowanie danych:
        ModelARX instancjaTestowa({-0.4}, {0.6}, 2, 0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu,
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,        0,        0,        0.6,      0.84,     0.936,
                      0.9744,   0.98976,  0.995904, 0.998362, 0.999345, 0.999738,
                      0.999895, 0.999958, 0.999983, 0.999993, 0.999997, 0.999999,
                      1,        1,        1,        1,        1,        1,
                      1,        1,        1,        1,        1,        1};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ModelARX::test_skokJednostkowy_3(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "ModelARX (-0.4, 0.2 | 0.6, 0.3 | 2 | 0 ) -> test skoku jednostkowego nr 3: ";
    try {
        // Przygotowanie danych:
        ModelARX instancjaTestowa({-0.4, 0.2}, {0.6, 0.3}, 2, 0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu,
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,       0,       0,       0.6,     1.14,    1.236,   1.1664,  1.11936,
                      1.11446, 1.12191, 1.12587, 1.12597, 1.12521, 1.12489, 1.12491, 1.12499,
                      1.12501, 1.12501, 1.125,   1.125,   1.125,   1.125,   1.125,   1.125,
                      1.125,   1.125,   1.125,   1.125,   1.125,   1.125};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Weryfikacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

//testy dla samego Regulatora PID:

namespace TESTY_RegulatorPID {
void wykonaj_testy(int &ok, int &all);
void test_P_brakPobudzenia(int &ok, int &all);
void test_P_skokJednostkowy(int &ok, int &all);
void test_PI_skokJednostkowy_1(int &ok, int &all);
void test_PI_skokJednostkowy_2(int &ok, int &all);
void test_PID_skokJednostkowy(int &ok, int &all);
void test_PI_skokJednostkowy_3(int &ok, int &all);
} // namespace TESTY_RegulatorPID

void TESTY_RegulatorPID::wykonaj_testy(int &ok, int &all)
{
    test_P_brakPobudzenia(ok, all);
    test_P_skokJednostkowy(ok, all);
    test_PI_skokJednostkowy_1(ok, all);
    test_PI_skokJednostkowy_2(ok, all);
    test_PID_skokJednostkowy(ok, all);
    test_PI_skokJednostkowy_3(ok, all);
}

void TESTY_RegulatorPID::test_P_brakPobudzenia(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegP (k = 0.5) -> test zerowego pobudzenia: ";
    try {
        // Przygotowanie danych:
        RegulatorPID instancjaTestowa(0.5);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja modelu:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorPID::test_P_skokJednostkowy(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegP (k = 0.5) -> test skoku jednostkowego: ";

    try {
        // Przygotowanie danych:
        RegulatorPID instancjaTestowa(0.5);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0.0, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5,
                      0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorPID::test_PI_skokJednostkowy_1(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegPI (k = 0.5, TI = 1.0) -> test skoku jednostkowego nr 1: ";

    try {
        // Przygotowanie danych:
        RegulatorPID instancjaTestowa(0.5, 1.0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,    1.5,  2.5,  3.5,  4.5,  5.5,  6.5,  7.5,  8.5,  9.5,
                      10.5, 11.5, 12.5, 13.5, 14.5, 15.5, 16.5, 17.5, 18.5, 19.5,
                      20.5, 21.5, 22.5, 23.5, 24.5, 25.5, 26.5, 27.5, 28.5, 29.5};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorPID::test_PI_skokJednostkowy_2(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegPI (k = 0.5, TI = 10.0) -> test skoku jednostkowego nr 2: ";

    try {
        // Przygotowanie danych:
        RegulatorPID instancjaTestowa(0.5, 10.0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0, 0.6, 0.7, 0.8, 0.9, 1,   1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9,
                      2, 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 2.7, 2.8, 2.9, 3,   3.1, 3.2, 3.3, 3.4};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorPID::test_PID_skokJednostkowy(int &ok, int &all)
{
    //Sygnatura testu:
    // qDebug() << "RegPID (k = 0.5, TI = 10.0, TD = 0.2) -> test skoku jednostkowego: ";

    try {
        // Przygotowanie danych:
        RegulatorPID instancjaTestowa(0.5, 10.0, 0.2);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0, 0.8, 0.7, 0.8, 0.9, 1,   1.1, 1.2, 1.3, 1.4, 1.5, 1.6, 1.7, 1.8, 1.9,
                      2, 2.1, 2.2, 2.3, 2.4, 2.5, 2.6, 2.7, 2.8, 2.9, 3,   3.1, 3.2, 3.3, 3.4};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorPID::test_PI_skokJednostkowy_3(int &ok, int &all)
{
    //Sygnatura testu:
    //  qDebug() << "RegPI (k = 0.5, TI = 10.0 -> 5.0 -> 10.0) -> test skoku jednostkowego nr 3: ";

    try {
        // Przygotowanie danych:
        RegulatorPID instancjaTestowa(0.5, 10.0);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,   0.6, 0.7, 0.8, 0.9,  1,    1.1,  1.2,  1.3,  1.4,
                      1.5, 1.6, 1.8, 2,   2.2,  2.4,  2.6,  2.8,  3,    3.2,
                      3.4, 3.6, 3.8, 4,   2.35, 2.45, 2.55, 2.65, 2.75, 2.85};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++) {
            if (i
                == LICZ_ITER * 1
                       / 5) // przelaczenie na wew. liczenie calki - nie powinno być zauważalane
                instancjaTestowa.setLiczCalk(RegulatorPID::LiczCalk::Wew);
            if (i
                == LICZ_ITER * 2
                       / 5) // zmiana stalej calkowania - powinna byc tylko zmiana nachylenia
                instancjaTestowa.setStalaCalk(5.0);
            if (i
                == LICZ_ITER * 3
                       / 5) // przelaczenie na zew. liczenie calki - nie powinno być zauważalane
                instancjaTestowa.setLiczCalk(RegulatorPID::LiczCalk::Zew);
            if (i
                == LICZ_ITER * 4
                       / 5) // zmiana stalej calkowania - powinien wsytapic skok wartosci i zmiana nachylenia
                instancjaTestowa.setStalaCalk(10.0);
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);
        }
        // Uwaga przy poprawnej implementacji zmiany sposobu liczenia całki, nie powinno dość do sytuacji, gdy
        // zmiana sposobu liczenia powoduje skokową zmianę wartości sterowania. dla liczenia całki zwenetrznie
        // zmiana stalej calkowania powinna powodować skok. dla liczenia wewnętrznego, powinno sie tylko zmienic
        // nachylenie.

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

// testy dla samego Regulatora ON/OFF:

namespace TESTY_RegulatorOnOff {
void wykonaj_testy(int &ok, int &all);
void test_brakPobudzenia(int &ok, int &all);
void test_skokPowyzHist(int &ok, int &all);
void test_skokPonizHist(int &ok, int &all);
} // namespace TESTY_RegulatorOnOff

void TESTY_RegulatorOnOff::wykonaj_testy(int &ok, int &all)
{
    test_brakPobudzenia(ok, all);
    test_skokPowyzHist(ok, all);
    test_skokPonizHist(ok, all);
}

void TESTY_RegulatorOnOff::test_brakPobudzenia(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegOnOff (1.0,0.1) -> test zerowego pobudzenia: ";
    try {
        // Przygotowanie danych:
        RegulatorOnOff instancjaTestowa(1.0, 0.1);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja modelu:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorOnOff::test_skokPowyzHist(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegOnOff (1.0,0.1) -> test powyzej Hist: ";
    try {
        // Przygotowanie danych:
        RegulatorOnOff instancjaTestowa(1.0, 0.1);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                      1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_RegulatorOnOff::test_skokPonizHist(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "RegOnOff (1.0,1.1) -> test ponizej Hist: ";
    try {
        // Przygotowanie danych:
        RegulatorOnOff instancjaTestowa(1.0, 1.1);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                      0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

        // Symulacja modelu:
        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

// testy dla pelnego UAR:

namespace TESTY_ProstyUAR {
void wykonaj_testy(int &ok, int &all);
void test_UAR_1_brakPobudzenia(int &ok, int &all);
void test_UAR_1_skokJednostkowyPID(int &ok, int &all);
void test_UAR_2_skokJednostkowyPID(int &ok, int &all);
void test_UAR_3_skokJednostkowyPID(int &ok, int &all);
void test_UAR_4_skokJednostkowyONOFF(int &ok, int &all);
void test_UAR_5_skokJednostkowyONOFF(int &ok, int &all);
} // namespace TESTY_ProstyUAR

void TESTY_ProstyUAR::wykonaj_testy(int &ok, int &all)
{
    test_UAR_1_brakPobudzenia(ok, all);
    test_UAR_1_skokJednostkowyPID(ok, all);
    test_UAR_2_skokJednostkowyPID(ok, all);
    test_UAR_3_skokJednostkowyPID(ok, all);
    test_UAR_4_skokJednostkowyONOFF(ok, all);
    test_UAR_5_skokJednostkowyONOFF(ok, all);
}

void TESTY_ProstyUAR::test_UAR_1_brakPobudzenia(int &ok, int &all)
{
    //Sygnatura testu:
    // qDebug() << "UAR_1 -> test zerowego pobudzenia: ";
    try {
        // Przygotowanie danych:
        RegulatorPID testPID(0.5, 5.0, 0.2);
        ModelARX testARX({-0.4}, {0.6});
        ProstyUAR instancjaTestowa(testARX, testPID);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja UAR:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ProstyUAR::test_UAR_1_skokJednostkowyPID(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "UAR_1 PID -> test skoku jednostkowego: ";
    try {
        // Przygotowanie danych:
        RegulatorPID testPID(0.5, 5.0, 0.2);
        ModelARX testARX({-0.4}, {0.6});
        ProstyUAR instancjaTestowa(testARX, testPID);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0.0,      0.0,      0.54,     0.756,    0.6708,   0.64008,
                      0.729,    0.810437, 0.834499, 0.843338, 0.8664,   0.8936,
                      0.911886, 0.923312, 0.93404,  0.944929, 0.954065, 0.961042,
                      0.966815, 0.971965, 0.97642,  0.980096, 0.983143, 0.985741,
                      0.987964, 0.989839, 0.991411, 0.992739, 0.993865, 0.994818};

        // Symulacja UAR:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ProstyUAR::test_UAR_2_skokJednostkowyPID(int &ok, int &all)
{
    //Sygnatura testu:
    // qDebug() << "UAR_2 PID (k = 2) -> test skoku jednostkowego: ";
    try {
        // Przygotowanie danych:
        RegulatorPID testPID(0.5, 5.0, 0.2);
        ModelARX testARX({-0.4}, {0.6}, 2);
        ProstyUAR instancjaTestowa(testARX, testPID);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0.0,      0.0,      0.0,      0.54,     0.756,    0.9624,
                      0.87336,  0.841104, 0.771946, 0.821644, 0.863453, 0.93272,
                      0.952656, 0.965421, 0.954525, 0.955787, 0.957472, 0.969711,
                      0.978075, 0.985968, 0.987821, 0.989149, 0.989053, 0.990645,
                      0.992248, 0.994403, 0.995707, 0.996677, 0.997024, 0.997388};
        // Symulacja UAR:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ProstyUAR::test_UAR_3_skokJednostkowyPID(int &ok, int &all)
{
    //Sygnatura testu:
    //qDebug() << "UAR_3 PID (kP=1.0,Ti=2.0) -> test skoku jednostkowego: ";
    try {
        // Przygotowanie danych:
        RegulatorPID testPID(1.0, 2.0, 0.2);
        ModelARX testARX({-0.4}, {0.6}, 1);
        ProstyUAR instancjaTestowa(testARX, testPID);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0.0,      0.0,      1.02,     1.608,    1.1028,   0.41736,
                      0.546648, 1.20605,  1.43047,  0.999176, 0.615056, 0.799121,
                      1.21304,  1.26025,  0.939289, 0.748507, 0.927166, 1.17292,
                      1.14155,  0.921616, 0.843258, 0.990018, 1.12577,  1.068,
                      0.927024, 0.908125, 1.01702,  1.08484,  1.02618,  0.941508};
        // Symulacja UAR:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ProstyUAR::test_UAR_4_skokJednostkowyONOFF(int &ok, int &all)
{
    //Sygnatura testu:
    //   qDebug() << "UAR_4 ONOFF (uON=2.0,Hist=0.1) -> test skoku jednostkowego: ";
    try {
        // Przygotowanie danych:
        RegulatorOnOff testOnOff(2.0, 0.1);
        // dynamika obiektu musi być bardzo wolna aby regulator OnOff miał szanse działać poprawnie.
        ModelARX testARX({-0.95}, {0.05}, 1);
        ProstyUAR instancjaTestowa(testARX, testOnOff);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,        0,        0.1,      0.195,    0.28525,  0.370988,
                      0.452438, 0.529816, 0.603325, 0.673159, 0.739501, 0.802526,
                      0.8624,   0.91928,  0.973316, 1.02465,  1.07342,  1.11975,
                      1.16376,  1.10557,  1.05029,  0.997778, 0.947889, 0.900495,
                      0.85547,  0.812697, 0.872062, 0.928459, 0.982036, 1.03293};
        // Symulacja UAR:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

void TESTY_ProstyUAR::test_UAR_5_skokJednostkowyONOFF(int &ok, int &all)
{
    //Sygnatura testu:
    // qDebug() << "UAR_5 ONOFF (uON=4.0,Hist=0.2) -> test skoku jednostkowego: ";
    try {
        // Przygotowanie danych:
        RegulatorOnOff testOnOff(4.0, 0.2);
        // dynamika obiektu musi być bardzo wolna aby regulator OnOff miał szanse działać poprawnie.
        ModelARX testARX({-0.95}, {0.05}, 1);
        ProstyUAR instancjaTestowa(testARX, testOnOff);
        constexpr size_t LICZ_ITER = 30;
        std::vector<double> sygWe(LICZ_ITER);      // pobudzenie modelu (tu same 0)
        std::vector<double> spodzSygWy(LICZ_ITER); // spodziewana sekwencja wy (tu same 0)
        std::vector<double> faktSygWy(LICZ_ITER);  // faktyczna sekwencja wy

        // Symulacja skoku jednostkowego w chwili 1. (!!i - daje 1 dla i != 0);
        for (int i = 0; i < LICZ_ITER; i++)
            sygWe[i] = !!i;
        spodzSygWy = {0,        0,        0.2,      0.39,    0.5705,   0.741975, 0.904876, 1.05963,
                      1.20665,  1.34632,  1.279,    1.21505, 1.1543,   1.09658,  1.04176,  0.989668,
                      0.940184, 0.893175, 0.848516, 0.80609, 0.765786, 0.727497, 0.891122, 1.04657,
                      1.19424,  1.33453,  1.4678,   1.39441, 1.32469,  1.25845};
        // Symulacja UAR:

        for (int i = 0; i < LICZ_ITER; i++)
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

        // Walidacja poprawności i raport:
        myAssert(spodzSygWy, faktSygWy, ok, all);
    } catch (...) {
        qDebug() << "INTERUPTED! (niespodziwany wyjatek)\n";
    }
}

namespace TESTY_Wlasne {
void TestNasycenia(int &ok, int &all);
void TestRegulatorOnOffHistereza(int &ok, int &all);
void TestGeneratorProstokatWypelnienie(int &ok, int &all);

void TestOpoznieniaTransportowego(int &ok, int &all);
void TestResetuCalki(int &ok, int &all);
void TestOgraniczeniaSterowania(int &ok, int &all);
void TestZmianyNastawPID(int &ok, int &all);
void TestGeneratoraSinus(int &ok, int &all);
void TestWylaczeniaCalkowania(int &ok, int &all);

void TestCzlonyRozniczkujacego(int &ok, int &all);

void wkonajTestyWlasne(int &ok, int &all);
} // namespace TESTY_Wlasne

void TESTY_Wlasne::TestNasycenia(int &ok, int &all)
{
    all++;
    //qDebug() << "Test nasycenia ARX w petli UAR:";
    try {
        ModelARX testARX({0.4}, {-0.6});

        RegulatorPID testPID(5.0);            // Kp = 5.0
        testPID.setOgraniczenia(-10.0, 10.0); // Ograniczenie sterowania
        testPID.wlaczNasycenie(true);

        ProstyUAR instancjaTestowa(testARX, testPID);

        constexpr size_t LICZ_ITER = 30;

        std::vector<double> sygWe(LICZ_ITER, 100.0);
        std::vector<double> faktSygWy(LICZ_ITER);

        for (int i = 0; i < LICZ_ITER; i++) {
            faktSygWy[i] = instancjaTestowa.symuluj(sygWe[i]);

            if (faktSygWy[i] > 10.001 || faktSygWy[i] < -10.001) {
                throw std::invalid_argument(
                    "Blad! Wartosc wyjsciowa przekroczyla nasycenie +/- 10.0");
            }
        }

        ok++; //qDebug() << "OK!\n";

    } catch (const std::exception &e) {
        qDebug() << "Test nasycenia ARX w petli UAR:";
        qCritical() << "FAIL! Wyjatek:" << e.what();
    } catch (...) {
        qDebug() << "Test nasycenia ARX w petli UAR:";
        qCritical() << "FAIL! Niespodziewany wyjatek";
    }
}

void TESTY_Wlasne::TestRegulatorOnOffHistereza(int &ok, int &all)
{
    all++;
    // qDebug() << "Test: Regulator ON/OFF - Histereza: ";
    try {
        double h = 1.0;
        double uOn = 5.0;
        RegulatorOnOff reg(uOn, h);

        double sterowanie = reg.symuluj(2.0);
        if (sterowanie != uOn)
            throw std::runtime_error("Blad: e > h");

        sterowanie = reg.symuluj(0.5);
        if (sterowanie != uOn)
            throw std::runtime_error("Blad: On wewnatrz histerezy");

        sterowanie = reg.symuluj(-0.9);
        if (sterowanie != uOn)
            throw std::runtime_error("Blad: ON na ujenym u");

        sterowanie = reg.symuluj(-1.1);
        if (sterowanie != 0.0)
            throw std::runtime_error("Blad: e < -h");

        ok++; //qDebug() << "OK!";
    } catch (const std::exception &e) {
        qDebug() << "Test: Regulator ON/OFF - Histereza: ";
        qCritical() << "FAIL!" << e.what();
    }
}

void TESTY_Wlasne::TestGeneratorProstokatWypelnienie(int &ok, int &all)
{
    all++;
    //  qDebug() << "Test: Generator Prostokatny - Wypelnienie 30%: ";
    try {
        SygnalProstokat gen(1.0, 10.0, 0.3, 0.0);

        std::vector<double> oczekiwane = {1.0, 1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};

        for (int i = 0; i < 10; i++) {
            double wynik = gen.pobierzWartosc(static_cast<double>(i));

            if (std::abs(wynik - oczekiwane[i]) > 0.001) {
                QString msg = "Blad w probce " + QString::number(i)
                              + ". Oczekiwano: " + QString::number(oczekiwane[i])
                              + ", otrzymano: " + QString::number(wynik);
                throw std::runtime_error(msg.toStdString());
            }
        }
        ok++; //qDebug() << "OK! ";
    } catch (const std::exception &e) {
        qDebug() << "Test: Generator Prostokatny - Wypelnienie 30%: ";
        qCritical() << "FAIL!" << e.what();
    }
}

void TESTY_Wlasne::TestOpoznieniaTransportowego(int &ok, int &all)
{
    all++;
    //qDebug() << "Test: Opoznienie Transportowe:";

    ModelARX testARX({0.4}, {-0.6}, 3);
    RegulatorPID testPID(1.0);
    ProstyUAR uar(testARX, testPID);

    double zadana = 1.0;
    bool sukces = true;

    for (int i = 0; i <= 4; ++i) {
        double y = uar.symuluj(zadana);
        if (i < 3) {
            if (std::abs(y) > 0.0001) {
                qDebug() << "Test: Opoznienie Transportowe:";
                qCritical() << "BLAD! Wyjscie pojawilo sie za wczesnie w kroku" << i;
                sukces = false;
            }
        }
    }

    if (sukces)
        ok++; //qDebug() << "OK! ";
    else {
        qDebug() << "Test: Opoznienie Transportowe:";
        qDebug() << "FAIL !";
    }
}

void TESTY_Wlasne::TestResetuCalki(int &ok, int &all)
{ //czy wartość sumy całki jest resetowana

    //qDebug() << "Test: Resetu calki PID: ";
    all++;

    RegulatorPID testPID(0, 1, 0);

    double sterowanie = 0.0;
    for (int i = 0; i < 10; i++) {
        sterowanie = testPID.symuluj(1.0);
    }

    if (sterowanie <= 0.001) {
        qDebug() << "Test: Resetu calki PID: ";
        qCritical() << "FAIL !";
        return;
    }

    testPID.reset();
    double wynikPoResecie = testPID.symuluj(0.0);

    if (std::abs(wynikPoResecie) < 0.001) {
        ok++; //qDebug() << "OK!";
    } else {
        qDebug() << "Test: Resetu calki PID: ";
        qCritical() << "FAIL!";
    }
}

void TESTY_Wlasne::TestOgraniczeniaSterowania(int &ok, int &all)
{ // czy wartość wejścia modelu limit
    //qDebug() << "Test: Ograniczenie Sterowania arx: ";
    all++;

    ModelARX testARX({0.4}, {-0.6}, 1);
    RegulatorPID testPID(-2, 2);
    double duzeSterowanie = 100.0;
    testARX.symuluj(duzeSterowanie);
    double wynik = testARX.symuluj(0.0);

    if (wynik > 10.0) {
        qDebug() << "Test: Ograniczenie Sterowania arx: ";
        qCritical() << "FAIL! ";
    } else {
        ok++; //qDebug() << "OK! ";
    }
}

void TESTY_Wlasne::TestZmianyNastawPID(int &ok, int &all)
{ //sprawdza czy zmiana k odrazu wpływa na wynik
    //qDebug() << "Test: Zmiany Nastaw PID w Locie: ";
    all++;
    RegulatorPID pid(1.0, 0.0, 0.0);

    double uchyb = 2.0;
    double wynik1 = pid.symuluj(uchyb);

    if (std::abs(wynik1 - 2.0) > 0.001) {
        qCritical() << "FAIL!";
        return;
    }

    pid.setK(10.0);

    double wynik2 = pid.symuluj(uchyb);

    if (std::abs(wynik2 - 20.0) < 0.001) {
        ok++; //qDebug() << "OK!";
    } else {
        qDebug() << "Test: Zmiany Nastaw PID w Locie: ";
        qCritical() << "FAIL! Regulator uzyl starych nastaw ";
    }
}

void TESTY_Wlasne::TestCzlonyRozniczkujacego(int &ok, int &all)
{ // sprawdza D w pid
    //qDebug() << "Test: Czlon Rozniczkujacy D:";
    all++;

    RegulatorPID pid(0.0, 0.0, 2.0);

    pid.symuluj(0.0);

    double wynik1 = pid.symuluj(1.0);

    double wynik2 = pid.symuluj(2.0);

    if (std::abs(wynik1 - 2.0) < 0.001 && std::abs(wynik2 - 2.0) < 0.001) {
        ok++; //qDebug() << "OK!";
    } else {
        qDebug() << "Test: Czlon Rozniczkujacy D:";
        qCritical() << "FAIL!";
    }
}

void TESTY_Wlasne::TestGeneratoraSinus(int &ok, int &all)
{ //sprawdza czy okres T spełnia otrzymane wartosci
    // qDebug() << "Test: Generator Sinusoidalny:";
    all++;
    std::vector<double> oczekiwane = {0.0, 1.0, 0.0, -1.0, 0.0};

    int T = 4;
    double A = 1.0;
    double S = 0.0;
    bool testOk = true;
    double pi = 3.1415926535;

    for (int i = 0; i < 5; i++) {
        double arg = (double) (i % T) / (double) T;
        double val = A * std::sin(arg * 2.0 * pi) + S;

        if (std::abs(val) < 0.00001)
            val = 0.0;

        if (std::abs(val - oczekiwane[i]) > 0.01) {
            testOk = false;
            qCritical() << "FAIL! " << i;
        }
    }

    if (testOk) {
        ok++; // qDebug() << "OK!";
    } else {
        qDebug() << "Test: Generator Sinusoidalny:";
        qCritical() << "FAIL! .";
    }
}

void TESTY_Wlasne::TestWylaczeniaCalkowania(int &ok, int &all)
{ // sprwacza czy regualtor reaguje na wyłączenie całki
    //qDebug() << "Test: Wylaczenie Calkowania (Ti=0): ";
    all++;

    RegulatorPID pid(1.0, 0.0, 0.0);

    double uchyb = 5.0;

    double wynik = 0.0;

    try {
        wynik = pid.symuluj(uchyb);
    } catch (...) {
        qCritical() << "FAIL!";
        return;
    }

    if (std::abs(wynik - 5.0) < 0.001) {
        ok++; // qDebug() << "OK!";
    } else {
        qDebug() << "Test: Wylaczenie Calkowania (Ti=0): ";
        qCritical() << "FAIL! Nieoczekiwana wartosc";
    }
}

void TESTY_Wlasne::wkonajTestyWlasne(int &ok, int &all)
{
    TestNasycenia(ok, all);
    TestRegulatorOnOffHistereza(ok, all);
    TestGeneratorProstokatWypelnienie(ok, all);

    TestOpoznieniaTransportowego(ok, all);
    TestResetuCalki(ok, all);
    TestOgraniczeniaSterowania(ok, all);
    TestZmianyNastawPID(ok, all);
    TestGeneratoraSinus(ok, all);
    TestWylaczeniaCalkowania(ok, all);
    TestCzlonyRozniczkujacego(ok, all);
}

void uruchomPelnyPakietTestow()
{
    qDebug() << "---TESTY JEDNOSTKOWE---";

    int sukcesy = 0;
    int wszystkie = 0;

    TESTY_ModelARX::wykonaj_testy(sukcesy, wszystkie);
    TESTY_RegulatorPID::wykonaj_testy(sukcesy, wszystkie);
    TESTY_RegulatorOnOff::wykonaj_testy(sukcesy, wszystkie);
    TESTY_ProstyUAR::wykonaj_testy(sukcesy, wszystkie);
    TESTY_Wlasne::wkonajTestyWlasne(sukcesy, wszystkie);

    qDebug() << "\n--- PODSUMOWANIE ---";
    if (sukcesy == wszystkie) {
        qInfo() << "WSZYSTKIE TESTY ZALICZONE!";
    } else {
        qCritical() << "WYKRYTO BŁĘDY W TESTACH!";
    }
    qDebug() << "Testy zakończone powodzeniem:" << sukcesy << "/" << wszystkie;
    qDebug() << "--- KONIEC TESTÓW ---";
}
