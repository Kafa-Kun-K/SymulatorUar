#ifndef GENERATORDIALOG_H
#define GENERATORDIALOG_H

#include "generator.h"
#include "uarservice.h"

#include <QDialog>
#include <memory>
#include <vector>

namespace Ui {
class GeneratorDialog;
}

class GeneratorDialog : public QDialog
{
    Q_OBJECT

public:
    explicit GeneratorDialog(UARService *serwis, QWidget *parent = nullptr);
    ~GeneratorDialog();

private slots:
    void on_comboTyp_currentIndexChanged(int index);

    void on_btnDodaj_clicked();
    void on_btnUsun_clicked();

    void on_buttonBox_accepted();
    void on_buttonBox_rejected();

private:
    Ui::GeneratorDialog *ui;
    UARService *serwis;

    std::vector<std::shared_ptr<KomponentSygnalu>> listaRobocza;

    void odswiezListe();
};

#endif // GENERATORDIALOG_H
