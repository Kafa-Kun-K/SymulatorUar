#include "mainwindow.h"
#include "arxsettingsdialog.h"
#include "generator.h"
#include "generatordialog.h"
#include "ui_mainwindow.h"

#include <QFileDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <algorithm>
#include <limits>
#include <memory>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    serwis = new UARService(this);
    connect(serwis, &UARService::stanZaktualizowany, this, &MainWindow::aktualizujWykresy);

    konfigurujWykresy();

    zatwierdzoneOknoCzasu = 50.0;
    ui->spinOknoCzasu->setValue(zatwierdzoneOknoCzasu);

    ui->spinTi->setMinimum(0.00);
    ui->spinInterwal->setMinimum(10);

    ui->spinK->setValue(0.5);
    ui->spinTi->setValue(5.0);
    ui->spinTd->setValue(0.2);
    ui->spinMinU->setValue(-10.0);
    ui->spinMaxU->setValue(10.0);

    ui->spinUon->setValue(2.0);
    ui->spinHistereza->setValue(0.1);

    ui->btnStop->setEnabled(false);

    auto connectSpin = [&](QDoubleSpinBox *box) {
        connect(box, &QAbstractSpinBox::editingFinished, this, &MainWindow::aktualizujParametry);
    };

    connect(ui->spinInterwal, &QAbstractSpinBox::editingFinished, [=]() {
        serwis->setInterwalSymulacji(ui->spinInterwal->value());
    });

    connect(ui->spinOknoCzasu, &QAbstractSpinBox::editingFinished, [=]() {
        zatwierdzoneOknoCzasu = ui->spinOknoCzasu->value();
    });

    connect(ui->checkNasycenie, &QCheckBox::toggled, [=](bool checked) {
        ui->spinMinU->setEnabled(checked);
        ui->spinMaxU->setEnabled(checked);
        aktualizujParametry();
    });

    connect(ui->checkAntiWindup, &QCheckBox::toggled, this, &MainWindow::aktualizujParametry);

    connectSpin(ui->spinK);
    connectSpin(ui->spinTi);
    connectSpin(ui->spinTd);
    connectSpin(ui->spinMinU);
    connectSpin(ui->spinMaxU);
    connectSpin(ui->spinUon);
    connectSpin(ui->spinHistereza);

    connect(ui->comboMetodaCalkowania,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            &MainWindow::aktualizujParametry);

    on_comboRegulator_currentIndexChanged(0);

    ui->spinMinU->setEnabled(ui->checkNasycenie->isChecked());
    ui->spinMaxU->setEnabled(ui->checkNasycenie->isChecked());

    aktualizujParametry();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnGeneratorSettings_clicked()
{
    GeneratorDialog dlg(serwis, this);
    dlg.exec();
}

void MainWindow::konfigurujWykresy()
{
    ui->plotSygnaly->addGraph();
    ui->plotSygnaly->graph(0)->setPen(QPen(Qt::red));
    ui->plotSygnaly->graph(0)->setName("Wartość zadana (w)");

    ui->plotSygnaly->addGraph();
    ui->plotSygnaly->graph(1)->setPen(QPen(Qt::blue));
    ui->plotSygnaly->graph(1)->setName("Wartość regulowana (y)");

    ui->plotSygnaly->xAxis->setLabel("Czas [s]");
    ui->plotSygnaly->yAxis->setLabel("Sygnały");

    ui->plotUchyb->addGraph();
    ui->plotUchyb->graph(0)->setPen(QPen(Qt::magenta));
    ui->plotUchyb->graph(0)->setName("Uchyb (e)");

    ui->plotUchyb->xAxis->setLabel("Czas [s]");
    ui->plotUchyb->yAxis->setLabel("Uchyb (e)");
    ui->plotUchyb->legend->setVisible(false);

    ui->plotSterowanie->addGraph();
    ui->plotSterowanie->graph(0)->setPen(QPen(Qt::green));
    ui->plotSterowanie->graph(0)->setName("Sterowanie (u)");

    ui->plotSterowanie->xAxis->setLabel("Czas [s]");
    ui->plotSterowanie->yAxis->setLabel("Sterowanie (u)");
    ui->plotSterowanie->legend->setVisible(false);

    ui->plotSkladowe->addGraph();
    ui->plotSkladowe->graph(0)->setPen(QPen(Qt::red));
    ui->plotSkladowe->graph(0)->setName("P");

    ui->plotSkladowe->addGraph();
    ui->plotSkladowe->graph(1)->setPen(QPen(Qt::green));
    ui->plotSkladowe->graph(1)->setName("I");

    ui->plotSkladowe->addGraph();
    ui->plotSkladowe->graph(2)->setPen(QPen(Qt::blue));
    ui->plotSkladowe->graph(2)->setName("D");

    ui->plotSkladowe->xAxis->setLabel("Czas [s]");
    ui->plotSkladowe->yAxis->setLabel("Składowe PID");

    ui->plotSygnaly->xAxis->setRange(50, zatwierdzoneOknoCzasu);
    ui->plotUchyb->xAxis->setRange(50, zatwierdzoneOknoCzasu);
    ui->plotSterowanie->xAxis->setRange(50, zatwierdzoneOknoCzasu);
    ui->plotSkladowe->xAxis->setRange(50, zatwierdzoneOknoCzasu);

    auto stylizujLegende = [&](QCustomPlot *plot, Qt::Alignment pozycja) {
        plot->legend->setVisible(true);
        plot->legend->setBorderPen(Qt::NoPen);
        plot->legend->setBrush(Qt::NoBrush);

        QFont legendaFont = font();
        legendaFont.setPointSize(8);
        plot->legend->setFont(legendaFont);

        plot->axisRect()->insetLayout()->setInsetAlignment(0, pozycja);
        plot->replot();
    };

    stylizujLegende(ui->plotSygnaly, Qt::AlignTop | Qt::AlignRight);
    stylizujLegende(ui->plotSkladowe, Qt::AlignTop | Qt::AlignRight);
}

void MainWindow::on_btnStart_clicked()
{
    serwis->setInterwalSymulacji(ui->spinInterwal->value());
    serwis->startSymulacji();
    ui->btnStop->setEnabled(true);
    ui->btnStart->setEnabled(false);
}

void MainWindow::on_btnStop_clicked()
{
    serwis->stopSymulacji();
    ui->btnStop->setEnabled(false);
    ui->btnStart->setEnabled(true);
}

void MainWindow::on_btnReset_clicked()
{
    serwis->resetSymulacji();
    ui->plotSygnaly->graph(0)->data()->clear();
    ui->plotSygnaly->graph(1)->data()->clear();
    ui->plotUchyb->graph(0)->data()->clear();
    ui->plotSterowanie->graph(0)->data()->clear();

    if (ui->plotSkladowe->graphCount() > 2) {
        ui->plotSkladowe->graph(0)->data()->clear();
        ui->plotSkladowe->graph(1)->data()->clear();
        ui->plotSkladowe->graph(2)->data()->clear();
    }

    ui->plotSygnaly->replot();
    ui->plotUchyb->replot();
    ui->plotSterowanie->replot();
    ui->plotSkladowe->replot();

    ui->btnStop->setEnabled(false);
    ui->btnStart->setEnabled(true);
}

void MainWindow::on_btnResetI_clicked()
{
    if (auto pid = serwis->pobierzRegulatorPID())
        pid->resetI();
}

void MainWindow::on_btnResetD_clicked()
{
    if (auto pid = serwis->pobierzRegulatorPID())
        pid->resetD();
}

void MainWindow::aktualizujParametry()
{
    serwis->ustawParametryPID(ui->spinK->value(), ui->spinTi->value(), ui->spinTd->value());
    serwis->ustawOgraniczeniaPID(ui->spinMinU->value(),
                                 ui->spinMaxU->value(),
                                 ui->checkNasycenie->isChecked(),
                                 ui->checkAntiWindup->isChecked());

    if (auto pid = serwis->pobierzRegulatorPID()) {
        RegulatorPID::LiczCalk m = (ui->comboMetodaCalkowania->currentIndex() == 0)
                                       ? RegulatorPID::LiczCalk::Wew
                                       : RegulatorPID::LiczCalk::Zew;
        pid->setLiczCalk(m);
    }

    serwis->ustawParametryOnOff(ui->spinUon->value(), ui->spinHistereza->value());
}

void MainWindow::on_comboRegulator_currentIndexChanged(int index)
{
    bool isPID = (index == 0);
    serwis->wlaczTrybPID(isPID);

    ui->labelPID->setEnabled(isPID);
    ui->labelK->setEnabled(isPID);
    ui->spinK->setEnabled(isPID);
    ui->labelTi->setEnabled(isPID);
    ui->spinTi->setEnabled(isPID);
    ui->labelTd->setEnabled(isPID);
    ui->spinTd->setEnabled(isPID);
    ui->comboMetodaCalkowania->setEnabled(isPID);
    ui->btnResetI->setEnabled(isPID);
    ui->btnResetD->setEnabled(isPID);
    ui->checkAntiWindup->setEnabled(isPID);
    ui->checkNasycenie->setEnabled(isPID);

    bool polaNasyceniaAktywne = isPID && ui->checkNasycenie->isChecked();
    ui->labelMinU->setEnabled(isPID);
    ui->spinMinU->setEnabled(polaNasyceniaAktywne);
    ui->labelMaxU->setEnabled(isPID);
    ui->spinMaxU->setEnabled(polaNasyceniaAktywne);

    ui->labelOnOff->setEnabled(!isPID);
    ui->labelUOn->setEnabled(!isPID);
    ui->spinUon->setEnabled(!isPID);
    ui->spinHistereza->setEnabled(!isPID);
    ui->labelHistereza->setEnabled(!isPID);

    ui->plotSkladowe->setEnabled(isPID);
    for (int i = 0; i < ui->plotSkladowe->graphCount(); ++i)
        ui->plotSkladowe->graph(i)->setVisible(isPID);

    if (!isPID)
        ui->plotSkladowe->setBackground(QBrush(QColor(240, 240, 240)));
    else
        ui->plotSkladowe->setBackground(QBrush(Qt::white));

    if (!this->signalsBlocked())
    {
        if (isPID) {
            for (int i = 0; i < ui->plotSkladowe->graphCount(); ++i)
                ui->plotSkladowe->graph(i)->data()->clear();
        }
    }
    ui->plotSkladowe->replot();
}

void MainWindow::aktualizujWykresy(double t, double y, double u, double e, double w)
{
    ui->plotSygnaly->graph(0)->addData(t, w);
    ui->plotSygnaly->graph(1)->addData(t, y);
    ui->plotUchyb->graph(0)->addData(t, e);
    ui->plotSterowanie->graph(0)->addData(t, u);

    if (ui->comboRegulator->currentIndex() == 0) {
        if (auto pid = serwis->pobierzRegulatorPID()) {
            if (ui->plotSkladowe->graphCount() > 2) {
                ui->plotSkladowe->graph(0)->addData(t, pid->getP());
                ui->plotSkladowe->graph(1)->addData(t, pid->getI());
                ui->plotSkladowe->graph(2)->addData(t, pid->getD());
            }
        }
    }

    double window = zatwierdzoneOknoCzasu;

    auto setupAxis = [&](QCustomPlot *p) {
        if (t < window) {
            p->xAxis->setRange(0, window);
        } else {
            p->xAxis->setRange(t, window, Qt::AlignRight);
        }

        double xMin = p->xAxis->range().lower;
        double xMax = p->xAxis->range().upper;

        double minVal = std::numeric_limits<double>::max();
        double maxVal = std::numeric_limits<double>::lowest();
        bool foundAny = false;

        for (int i = 0; i < p->graphCount(); ++i) {
            auto data = p->graph(i)->data();

            auto itBegin = data->findBegin(xMin);
            auto itEnd = data->findEnd(xMax);

            for (auto it = itBegin; it != itEnd; ++it) {
                if (it->key < xMin || it->key > xMax)
                    continue;

                minVal = std::min(minVal, it->value);
                maxVal = std::max(maxVal, it->value);
                foundAny = true;
            }
        }

        if (!foundAny)
            return;

        double range = maxVal - minVal;

        if (range < 1e-6)
            range = 1.0;

        double margin = 0.1 * range;

        p->yAxis->setRange(minVal - margin, maxVal + margin);

        p->replot();
    };

    setupAxis(ui->plotSygnaly);
    setupAxis(ui->plotUchyb);
    setupAxis(ui->plotSterowanie);
    setupAxis(ui->plotSkladowe);
}

void MainWindow::on_btnArxSettings_clicked()
{
    ArxSettingsDialog dlg(this);
    if (auto arx = serwis->pobierzModelARX()) {
        dlg.setParametry(arx->get_A(), arx->get_B(), arx->get_k(), arx->get_odchylenieStandard());
        dlg.setOgraniczenia(arx->getOgraniczenia(),
                            arx->getLimitMinU(),
                            arx->getLimitMaxU(),
                            arx->getLimitMinY(),
                            arx->getLimitMaxY());
    }
    if (dlg.exec() == QDialog::Accepted) {
        serwis->ustawParametryARX(dlg.getA(), dlg.getB(), dlg.getK(), dlg.getSzum());
        if (auto arx = serwis->pobierzModelARX()) {
            arx->setOgraniczenia(dlg.getOgraniczeniaWlaczone());
            arx->setLimityU(dlg.getMinU(), dlg.getMaxU());
            arx->setLimityY(dlg.getMinY(), dlg.getMaxY());
        }
    }
}

void MainWindow::on_btnZapiszKonfig_clicked()
{
    QString path = QFileDialog::getSaveFileName(this, "Zapisz konfigurację", "", "JSON (*.json)");
    if (path.isEmpty())
        return;

    QJsonObject json;
    json["interwal"] = ui->spinInterwal->value();
    json["okno_czasu"] = ui->spinOknoCzasu->value();

    json["reg_typ"] = ui->comboRegulator->currentIndex();
    json["pid_k"] = ui->spinK->value();
    json["pid_ti"] = ui->spinTi->value();
    json["pid_td"] = ui->spinTd->value();
    json["pid_metoda"] = ui->comboMetodaCalkowania->currentIndex();
    json["pid_nasycenie"] = ui->checkNasycenie->isChecked();
    json["pid_min"] = ui->spinMinU->value();
    json["pid_max"] = ui->spinMaxU->value();
    json["pid_aw"] = ui->checkAntiWindup->isChecked();
    json["onoff_uon"] = ui->spinUon->value();
    json["onoff_hist"] = ui->spinHistereza->value();

    if (auto arx = serwis->pobierzModelARX()) {
        QJsonArray tabA, tabB;
        for (double v : arx->get_A())
            tabA.append(v);
        for (double v : arx->get_B())
            tabB.append(v);
        json["arx_A"] = tabA;
        json["arx_B"] = tabB;
        json["arx_k"] = arx->get_k();
        json["arx_szum"] = arx->get_odchylenieStandard();
        json["arx_ograniczenia"] = arx->getOgraniczenia();
        json["arx_min_u"] = arx->getLimitMinU();
        json["arx_max_u"] = arx->getLimitMaxU();
        json["arx_min_y"] = arx->getLimitMinY();
        json["arx_max_y"] = arx->getLimitMaxY();
    }

    QJsonArray tablicaSygnalow;
    if (auto gen = serwis->pobierzGenerator()) {
        for (const auto &sygnał : gen->getSkladniki()) {
            if (sygnał) {
                tablicaSygnalow.append(sygnał->toJSON());
            }
        }
    }
    json["lista_sygnalow"] = tablicaSygnalow;

    QJsonDocument doc(json);
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        ui->statusbar->showMessage("Zapisano konfigurację pomyślnie!", 5000);
    }
}

void MainWindow::on_btnWczytajKonfig_clicked()
{
    QString path = QFileDialog::getOpenFileName(this, "Wczytaj konfigurację", "", "JSON (*.json)");
    if (path.isEmpty())
        return;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return;

    QJsonObject json = QJsonDocument::fromJson(file.readAll()).object();
    file.close();

    this->blockSignals(true);

    if (json.contains("interwal"))
        ui->spinInterwal->setValue(json["interwal"].toInt());
    if (json.contains("okno_czasu")) {
        double val = json["okno_czasu"].toDouble();
        ui->spinOknoCzasu->setValue(val);
        zatwierdzoneOknoCzasu = val;
    }

    if (json.contains("reg_typ")) {
        ui->comboRegulator->setCurrentIndex(json["reg_typ"].toInt());
        on_comboRegulator_currentIndexChanged(json["reg_typ"].toInt());
    }
    if (json.contains("pid_k"))
        ui->spinK->setValue(json["pid_k"].toDouble());
    if (json.contains("pid_ti"))
        ui->spinTi->setValue(json["pid_ti"].toDouble());
    if (json.contains("pid_td"))
        ui->spinTd->setValue(json["pid_td"].toDouble());
    if (json.contains("pid_metoda"))
        ui->comboMetodaCalkowania->setCurrentIndex(json["pid_metoda"].toInt());
    if (json.contains("pid_nasycenie")) {
        bool state = json["pid_nasycenie"].toBool();
        ui->checkNasycenie->setChecked(state);
        ui->spinMinU->setEnabled(state);
        ui->spinMaxU->setEnabled(state);
    }
    if (json.contains("pid_min"))
        ui->spinMinU->setValue(json["pid_min"].toDouble());
    if (json.contains("pid_max"))
        ui->spinMaxU->setValue(json["pid_max"].toDouble());
    if (json.contains("pid_aw"))
        ui->checkAntiWindup->setChecked(json["pid_aw"].toBool());

    if (json.contains("onoff_uon"))
        ui->spinUon->setValue(json["onoff_uon"].toDouble());
    if (json.contains("onoff_hist"))
        ui->spinHistereza->setValue(json["onoff_hist"].toDouble());

    if (json.contains("arx_A") && json.contains("arx_B")) {
        std::vector<double> A, B;
        const QJsonArray ja = json["arx_A"].toArray();
        for (const auto &val : ja)
            A.push_back(val.toDouble());
        const QJsonArray jb = json["arx_B"].toArray();
        for (const auto &val : jb)
            B.push_back(val.toDouble());
        int k = json["arx_k"].toInt();
        double szum = json["arx_szum"].toDouble();

        serwis->ustawParametryARX(A, B, k, szum);

        if (auto arx = serwis->pobierzModelARX()) {
            if (json.contains("arx_ograniczenia"))
                arx->setOgraniczenia(json["arx_ograniczenia"].toBool());

            double minU = json.contains("arx_min_u") ? json["arx_min_u"].toDouble() : -10.0;
            double maxU = json.contains("arx_max_u") ? json["arx_max_u"].toDouble() : 10.0;
            arx->setLimityU(minU, maxU);

            double minY = json.contains("arx_min_y") ? json["arx_min_y"].toDouble() : -100.0;
            double maxY = json.contains("arx_max_y") ? json["arx_max_y"].toDouble() : 100.0;
            arx->setLimityY(minY, maxY);
        }
    }

    if (json.contains("lista_sygnalow")) {
        serwis->wyczyscKompozycje();

        QJsonArray tablica = json["lista_sygnalow"].toArray();
        for (const auto &item : tablica) {
            QJsonObject obj = item.toObject();
            QString typ = obj["typ"].toString();

            std::shared_ptr<KomponentSygnalu> nowySygnal;

            if (typ == "prostokat") {
                nowySygnal = std::make_shared<SygnalProstokat>(obj["A"].toDouble(),
                                                               obj["T"].toDouble(),
                                                               obj["p"].toDouble(),
                                                               obj["S"].toDouble());
            } else if (typ == "sinus") {
                nowySygnal = std::make_shared<SygnalSinus>(obj["A"].toDouble(),
                                                           obj["T"].toDouble(),
                                                           obj["S"].toDouble());
            } else if (typ == "stala") {
                nowySygnal = std::make_shared<SygnalStala>(obj["S"].toDouble());
            }

            if (nowySygnal) {
                serwis->dodajSygnalDoKompozycji(nowySygnal);
            }
        }
    }

    this->blockSignals(false);
    serwis->setInterwalSymulacji(ui->spinInterwal->value());
    aktualizujParametry();
    ui->statusbar->showMessage("Wczytano konfigurację!", 5000);
}
