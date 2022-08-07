#include "testwithcostumsetting.h"
#include "ui_testwithcostumsetting.h"
#include <iostream>
#include <QDebug>
#include <QDoubleValidator>
testWithCostumSetting::testWithCostumSetting(int &hiddenNum,int &testNum,
                                             float &learningRate, QWidget *parent) :
    QWidget(parent), ui(new Ui::testWithCostumSetting), hiddenNum(hiddenNum), testNum(testNum),
    learningRate(learningRate)
{
    ui->setupUi(this);

    ui->learnRatLineEdit->setFocus();
    ui->learnRatLineEdit->setClearButtonEnabled(true);

    auto dv = new QDoubleValidator(0.0, 5.0, 2);
    dv->setNotation(QDoubleValidator::StandardNotation);
    ui->learnRatLineEdit->setValidator(dv);
    //ui->learnRatLineEdit->setInputMask("00.0");
    //ui->learnRatLineEdit->setText("");

    ui->hiddenLineEdit->setFocus();
    ui->hiddenLineEdit->setClearButtonEnabled(true);
    ui->hiddenLineEdit->setInputMask("000");
    ui->hiddenLineEdit->setText("");

    ui->numTestLineEidit->setFocus();
    ui->numTestLineEidit->setClearButtonEnabled(true);
    ui->numTestLineEidit->setInputMask("00000");
    ui->numTestLineEidit->setText("");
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


