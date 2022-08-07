#ifndef TESTWITHCOSTUMSETTING_H
#define TESTWITHCOSTUMSETTING_H

#include <QWidget>

namespace Ui {
class testWithCostumSetting;
}

class testWithCostumSetting : public QWidget
{
    Q_OBJECT

public:
    explicit testWithCostumSetting(int &hiddenNum,
                                   int &testNum, float &learningRate, QWidget *parent = nullptr);
    ~testWithCostumSetting();

private slots:
    void on_registerDataButton_clicked();
private:
    Ui::testWithCostumSetting *ui;
    int &hiddenNum;
    int &testNum;
    float &learningRate;
};

#endif // TESTWITHCOSTUMSETTING_H
