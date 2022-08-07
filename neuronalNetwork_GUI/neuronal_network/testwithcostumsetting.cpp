#include "testwithcostumsetting.h"
#include "ui_testwithcostumsetting.h"
#include <iostream>
#include <QDebug>
testWithCostumSetting::testWithCostumSetting(int hiddenNum,int testNum,
                                             float learningRate, QWidget *parent) :
    QWidget(parent), hiddenNum(hiddenNum), testNum(testNum), learningRate(learningRate),
    ui(new Ui::testWithCostumSetting)
{
    ui->setupUi(this);
}

testWithCostumSetting::~testWithCostumSetting()
{
    delete ui;
}



void testWithCostumSetting::on_registerDataButton_clicked()
{
    QString st;
    st = ui->learnRatLineEdit->text();
    qDebug() << st;
}

