#include "mainwindow.h"

#include <QApplication>

#ifdef RUN_TESTS
#include "testy_uar.h"
#include "uarservice.h"

#include <QTest>

#endif

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

#ifdef RUN_TESTS

    uruchomPelnyPakietTestow();

#else

    MainWindow w;
    w.show();
    return a.exec();

#endif
}
