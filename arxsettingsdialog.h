#ifndef ARXSETTINGSDIALOG_H
#define ARXSETTINGSDIALOG_H

#include <QDialog>
#include <vector>

namespace Ui {
class ArxSettingsDialog;
}

class ArxSettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ArxSettingsDialog(QWidget *parent = nullptr);
    ~ArxSettingsDialog();

    std::vector<double> getA() const;
    std::vector<double> getB() const;
    int getK() const;
    double getSzum() const;

    bool getOgraniczeniaWlaczone() const;
    double getMinU() const;
    double getMaxU() const;
    double getMinY() const;
    double getMaxY() const;

    void setParametry(const std::vector<double> &A,
                      const std::vector<double> &B,
                      int k,
                      double szum);
    void setOgraniczenia(bool wlaczone, double minU, double maxU, double minY, double maxY);

private:
    Ui::ArxSettingsDialog *ui;
    std::vector<double> stringToVector(QString text) const;
    QString vectorToString(const std::vector<double> &vec) const;
};
#endif // ARXSETTINGSDIALOG_H
