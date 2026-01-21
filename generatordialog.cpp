#include "generatordialog.h"
#include "generator.h"
#include "ui_generatordialog.h"

GeneratorDialog::GeneratorDialog(UARService *serwis, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GeneratorDialog)
    , serwis(serwis)
{
    ui->setupUi(this);

    if (auto gen = serwis->pobierzGenerator()) {
        listaRobocza = gen->getSkladniki();
    }

    ui->spinOkres->setValue(10.0);
    ui->spinAmplituda->setValue(1.0);
    ui->spinWypelnienie->setValue(0.5);

    odswiezListe();
}

GeneratorDialog::~GeneratorDialog()
{
    delete ui;
}

void GeneratorDialog::odswiezListe()
{
    ui->listSygnaly->clear();
    for (const auto &s : listaRobocza) {
        if (s) {
            ui->listSygnaly->addItem(s->opis());
        }
    }
}

void GeneratorDialog::on_comboTyp_currentIndexChanged(int index)
{
    if (index == 0) {
        ui->spinAmplituda->setEnabled(true);
        ui->spinOkres->setEnabled(true);
        ui->spinWypelnienie->setEnabled(true);
    } else if (index == 1) {
        ui->spinAmplituda->setEnabled(true);
        ui->spinOkres->setEnabled(true);
        ui->spinWypelnienie->setEnabled(false);
    } else if (index == 2) {
        ui->spinAmplituda->setEnabled(false);
        ui->spinOkres->setEnabled(false);
        ui->spinWypelnienie->setEnabled(false);
    }
}

void GeneratorDialog::on_btnDodaj_clicked()
{
    std::shared_ptr<KomponentSygnalu> nowySygnal;

    double A = ui->spinAmplituda->value();
    double T = ui->spinOkres->value();
    double p = ui->spinWypelnienie->value();
    double S = ui->spinStala->value();

    int typIndex = ui->comboTyp->currentIndex();

    switch (typIndex) {
    case 0:
        nowySygnal = std::make_shared<SygnalProstokat>(A, T, p, S);
        break;
    case 1:
        nowySygnal = std::make_shared<SygnalSinus>(A, T, S);
        break;
    case 2:
        nowySygnal = std::make_shared<SygnalStala>(S);
        break;
    }

    if (nowySygnal) {
        listaRobocza.push_back(nowySygnal);
        odswiezListe();
    }
}

void GeneratorDialog::on_btnUsun_clicked()
{
    int row = ui->listSygnaly->currentRow();
    if (row >= 0 && row < (int) listaRobocza.size()) {
        listaRobocza.erase(listaRobocza.begin() + row);
        odswiezListe();
    }
}

void GeneratorDialog::on_buttonBox_accepted()
{
    serwis->wyczyscKompozycje();
    for (const auto &s : listaRobocza) {
        serwis->dodajSygnalDoKompozycji(s);
    }
    accept();
}

void GeneratorDialog::on_buttonBox_rejected()
{
    reject();
}
