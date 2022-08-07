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
    explicit testWithCostumSetting(int hiddenNum = 0,
                                   int testNum = 0, float learningRate = 0, QWidget *parent = nullptr);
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
