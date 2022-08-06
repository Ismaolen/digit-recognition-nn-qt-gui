#include "testwithcostumsetting.h"
#include "ui_testwithcostumsetting.h"

testWithCostumSetting::testWithCostumSetting(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::testWithCostumSetting)
{
    ui->setupUi(this);
}

testWithCostumSetting::~testWithCostumSetting()
{
    delete ui;
}
