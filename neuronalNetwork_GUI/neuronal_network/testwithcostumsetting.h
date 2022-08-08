#ifndef TESTWITHCOSTUMSETTING_H
#define TESTWITHCOSTUMSETTING_H

#include "displaytestresult.h"
#include <QWidget>

namespace Ui {
class testWithCostumSetting;
}

class testWithCostumSetting : public QWidget
{
    Q_OBJECT

public:
    explicit testWithCostumSetting(QWidget *parent = nullptr);
    ~testWithCostumSetting();

private slots:
    void on_registerDataButton_clicked();
private:
    Ui::testWithCostumSetting *ui;
    int hiddenNum;
    int testNum;
    float learningRate;
    DisplayTestResult *testResult;
    ProgressLoading * progress;
};

#endif // TESTWITHCOSTUMSETTING_H
