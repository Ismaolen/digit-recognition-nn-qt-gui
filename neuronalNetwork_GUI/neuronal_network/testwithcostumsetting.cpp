#include "testwithcostumsetting.h"
#include "qmessagebox.h"
#include "ui_testwithcostumsetting.h"
#include <iostream>
#include <QDebug>
#include <QDoubleValidator>
#include <QIntValidator>
testWithCostumSetting::testWithCostumSetting(QWidget *parent) :
    QWidget(parent), ui(new Ui::testWithCostumSetting)
{
    ui->setupUi(this);

    progress = new ProgressLoading(this);
    progress->setVisible(false);



    ui->learnRatLineEdit->setClearButtonEnabled(true);
    auto dv = new QDoubleValidator(0.0, 5.0, 2);    // acseept alone floatnumber between 0.0 und 5.0
    dv->setNotation(QDoubleValidator::StandardNotation); /// to aktive the validator
    ui->learnRatLineEdit->setValidator(dv);             /// to set it


    ui->hiddenLineEdit->setClearButtonEnabled(true);
    auto iv1 = new QIntValidator(1,100);
    ui->hiddenLineEdit->setValidator(iv1);

    ui->numTestLineEidit->setClearButtonEnabled(true);
    auto iv2 = new QIntValidator(1000, 60000);
    ui->numTestLineEidit->setValidator(iv2);

}

testWithCostumSetting::~testWithCostumSetting()
{
    delete ui;
}



void testWithCostumSetting::on_registerDataButton_clicked()
{
    hiddenNum = ui->hiddenLineEdit->text().toInt();
    learningRate = ui->learnRatLineEdit->text().toFloat();
    testNum = ui->numTestLineEidit->text().toInt();
    QString invalidHidddenInput = "     Please enter only hidden number between 1 and 100";


    QString invalidTestNumInput = "Invalid Test number:";
    QString withColor = "       1- Please enter only Test Number between 1000 and 60000";
    if(hiddenNum > 100 || hiddenNum < 1 || testNum > 60000 || testNum < 1000 || learningRate > 9.9 || learningRate < 0.1){
        QMessageBox reply;
         //setStyleSheet("QMessageBox{background: #FFFFFF;  border: none;font-family: Arial; font-style: normal;  font-size: 9pt; color: #000000 ; }");
            this->setStyleSheet("QMessageBox{background: #FFFFFF;  border: none;font-family: Arial; font-style: normal;  font-size: 9pt; color: #000000 ; }");
         reply.information(this, "Invalid input",
                           "<font style='color:#000000;' style='background-color:#FFFFFF;' style='font-size: 17pt;'>"
                                                  ""+invalidTestNumInput+""
                                                                         "<br /></font>"
                           "<font style='color:red;' style='background-color:#FFFFFF;' style='font-size: 14pt;'>"
                                                                  ""+withColor+""
                               "<br /></font>"
                                "<font style='color:#000000;' style='background-color:#FFFFFF;' style='font-size: 17pt;'>"
                                                                               "Invalid Hidden number:"
                                                                               "<br /></font>"
                                 "<font style='color:red;' style='background-color:#FFFFFF;' style='font-size: 14pt;'>"
                                                                               ""+invalidHidddenInput+""
                                                                                                      "</font>");
        ui->numTestLineEidit->clear();
        ui->hiddenLineEdit->clear();
        ui->learnRatLineEdit->clear();
    }
    else{
        ui->frame->setVisible(false);
        testResult = new DisplayTestResult(this, progress, 2, hiddenNum, learningRate, testNum);   // Creat QWidget for Drawing on MainWindow
        testResult->show();

    }

}


