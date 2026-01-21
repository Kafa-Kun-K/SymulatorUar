#include "arxsettingsdialog.h"
#include "ui_arxsettingsdialog.h"

#include <QStringList>

ArxSettingsDialog::ArxSettingsDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ArxSettingsDialog)
{
    ui->setupUi(this);

    connect(ui->checkOgraniczenia, &QCheckBox::toggled, [=](bool checked) {
        ui->spinMinU->setEnabled(checked);
        ui->spinMaxU->setEnabled(checked);

        ui->spinMinY->setEnabled(checked);
        ui->spinMaxY->setEnabled(checked);
    });
    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    bool czyWlaczone = ui->checkOgraniczenia->isChecked();
    ui->spinMinU->setEnabled(czyWlaczone);
    ui->spinMaxU->setEnabled(czyWlaczone);
    ui->spinMinY->setEnabled(czyWlaczone);
    ui->spinMaxY->setEnabled(czyWlaczone);
}

ArxSettingsDialog::~ArxSettingsDialog()
{
    delete ui;
}

std::vector<double> ArxSettingsDialog::getA() const
{
    return stringToVector(ui->editA->text());
}
std::vector<double> ArxSettingsDialog::getB() const
{
    return stringToVector(ui->editB->text());
}
int ArxSettingsDialog::getK() const
{
    return ui->spinK->value();
}
double ArxSettingsDialog::getSzum() const
{
    return ui->spinSzum->value();
}

bool ArxSettingsDialog::getOgraniczeniaWlaczone() const
{
    return ui->checkOgraniczenia->isChecked();
}
double ArxSettingsDialog::getMinU() const
{
    return ui->spinMinU->value();
}
double ArxSettingsDialog::getMaxU() const
{
    return ui->spinMaxU->value();
}
double ArxSettingsDialog::getMinY() const
{
    return ui->spinMinY->value();
}
double ArxSettingsDialog::getMaxY() const
{
    return ui->spinMaxY->value();
}

void ArxSettingsDialog::setParametry(const std::vector<double> &A,
                                     const std::vector<double> &B,
                                     int k,
                                     double szum)
{
    ui->editA->setText(vectorToString(A));
    ui->editB->setText(vectorToString(B));
    ui->spinK->setValue(k);
    ui->spinSzum->setValue(szum);
}

void ArxSettingsDialog::setOgraniczenia(
    bool wlaczone, double minU, double maxU, double minY, double maxY)
{
    ui->checkOgraniczenia->setChecked(wlaczone);
    ui->spinMinU->setValue(minU);
    ui->spinMaxU->setValue(maxU);
    ui->spinMinY->setValue(minY);
    ui->spinMaxY->setValue(maxY);
}

std::vector<double> ArxSettingsDialog::stringToVector(QString text) const
{
    std::vector<double> vec;

    for (const QString &s : text.split(' ', Qt::SkipEmptyParts)) {
        QString liczbaStr = s;
        liczbaStr.replace(',', '.');

        bool ok;
        double v = liczbaStr.toDouble(&ok);
        if (ok) {
            vec.push_back(v);
        }
    }

    while (vec.size() < 3) {
        vec.push_back(0.0);
    }

    return vec;
}

QString ArxSettingsDialog::vectorToString(const std::vector<double> &vec) const
{
    QStringList sl;
    for (double v : vec)
        sl << QString::number(v);
    return sl.join(" ");
}
