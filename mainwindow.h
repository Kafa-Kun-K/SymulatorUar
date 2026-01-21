#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "qcustomplot.h"
#include "uarservice.h"

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnStart_clicked();
    void on_btnStop_clicked();
    void on_btnReset_clicked();
    void on_btnResetI_clicked();
    void on_btnResetD_clicked();

    void on_btnArxSettings_clicked();
    void on_btnGeneratorSettings_clicked();

    void on_btnZapiszKonfig_clicked();
    void on_btnWczytajKonfig_clicked();

    void aktualizujParametry();
    void on_comboRegulator_currentIndexChanged(int index);

    void aktualizujWykresy(double t, double y, double u, double e, double w);

private:
    Ui::MainWindow *ui;
    UARService *serwis;
    double zatwierdzoneOknoCzasu;

    void konfigurujWykresy();
};
#endif // MAINWINDOW_H
