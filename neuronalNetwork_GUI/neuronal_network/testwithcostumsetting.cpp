#include "testwithcostumsetting.h"
#include "ui_testwithcostumsetting.h"
#include <iostream>
#include <QDebug>
testWithCostumSetting::testWithCostumSetting(int &hiddenNum,int &testNum,
                                             float &learningRate, QWidget *parent) :
    QWidget(parent), ui(new Ui::testWithCostumSetting), hiddenNum(hiddenNum), testNum(testNum),
    learningRate(learningRate)
{
    ui->setupUi(this);
    ui->learnRatLineEdit->setClearButtonEnabled(true); // to clear Text if Wrong
    ui->hiddenLineEdit->setClearButtonEnabled(true);
    ui->numTestLineEidit->setClearButtonEnabled(true);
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

