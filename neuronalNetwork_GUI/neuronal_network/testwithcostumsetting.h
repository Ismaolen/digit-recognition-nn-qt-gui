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
    explicit testWithCostumSetting(QWidget *parent = nullptr);
    ~testWithCostumSetting();

private:
    Ui::testWithCostumSetting *ui;
};

#endif // TESTWITHCOSTUMSETTING_H
