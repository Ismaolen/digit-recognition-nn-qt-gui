#include "mainwindow.h"
#include "qprogressbar.h"
#include "ui_mainwindow.h"
#include "ui_progressloading.h"
#include <QTextStream>
#include <QLabel>
#include <chrono>
#include <thread>
#include <QThread>
#include <qapplication.h>
#include <QCoreApplication>
#include <QColor>
#include <QTimer>
#include <QTime>
#include <qevent.h>
#include <QEvent>
#include <unistd.h>
#include <vector>
#include <QDebug>
#include <QMessageBox>
#include <QProgressDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    progress = new ProgressLoading(this);
    progress->setVisible(false);
    ui->centralwidget->setVisible(true);
    this->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_startDefualtTestDate_clicked() // if Pressed will be start trining an draw Test Digits with Defualt Setting
{
    ui->startDefualtTestDate->setDisabled(true);
    ui->programExit->setDisabled(true);
    ui->startCostumTestData->setDisabled(true);
    ui->centralwidget->setVisible(false); // to hide all main Button
//ui->startCostumTestData->setVisible(false); // to hide sum button

    testResult = new DisplayTestResult(this, progress);   // Creat QWidget for Drawing on MainWindow
    setCentralWidget(testResult);           // to draw QWidget on all MainWindow
    testResult->show();                         // draw QWidget on Drawing on Mainwindow


}


void MainWindow::on_startCostumTestData_clicked()
{

    int hiddenNum = 0;
    int testNum = 0;
    float learningRate = 0.0f;
    ui->centralwidget->setVisible(false);
    costum = new testWithCostumSetting(hiddenNum, testNum, learningRate, this);
    //setCentralWidget(costum);
    costum->show();
    qDebug() << hiddenNum;
    if(hiddenNum !=0 && testNum !=0 && learningRate !=0){

    testResult = new DisplayTestResult(this, progress, 2, hiddenNum, learningRate, testNum);   // Creat QWidget for Drawing on MainWindow
    setCentralWidget(testResult);           // to draw QWidget on all MainWindow
    testResult->show();                         // draw QWidget on Drawing on Mainwindow
}
}


void MainWindow::on_programExit_clicked()
{
    this->close();
}



