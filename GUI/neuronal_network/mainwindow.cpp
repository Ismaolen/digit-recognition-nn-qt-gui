#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTextStream>
#include <QLabel>
#include "Reader.h"
#include "Network.h"
#include "UI.h"
#include <chrono>
#include <thread>
#include <QThread>
#include <qapplication.h>
#include <QCoreApplication>
#include <QColor>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    QString numoutTest = "";
    ui->setupUi(this);
    UI ziffererkennung;
    Reader images, labels, testImages, testLabels;
    ziffererkennung.fileRead(images, labels, testImages, testLabels);
    Network *network1 = ziffererkennung.defNetworkDeminsion(1);
    int miniBatchSize1 = 10, numTests1 = 1000;
    float learningRate1 = 1;
    ziffererkennung.trining(numTests1, miniBatchSize1, learningRate1, *network1, images, labels, 1, 1);
    //ui->lab->setStyleSheet("QLabel { background-color : black; color : white; }");
    using namespace std::this_thread;
    using namespace std::chrono;
    sleep_until(system_clock::now() + seconds(2));
    float  sumResultProzent = 0.0f;
    int correct(0);
    int f = 0;
    for (int m = 0; m < 9; m++)
    {
        for (int i = 0; i < 784; i++) {
            network1->setInputValue(testImages.getPixel(m * 784 + i), i);
           if(i >= 140 && !(i > 643)){
            f++;
                if (testImages.getPixel(m * 784 + i) == 0) {
                    numoutTest += " ";

                } else if (testImages.getPixel(m * 784 + i) != 0) {
                    numoutTest+= "X ";
                }
                if (f == 28) {
                    f = 0;
                   numoutTest += "\n";
              }
            }
        }

        network1->think();
        network1->findRightAnswerAndCost(testLabels.getLabel(m));
        correct += network1->ist_richtig();
           // std::cout << endl << "Machines Answer : " << network1->getAntwort() << endl;
            ///std::cout << endl << "Accumulated Accuracy : " << 100 * ((float) (correct) / (float) (m + 1)) << "% " << endl;
            ui->lab->clear();
            sleep_until(system_clock::now() + seconds(5));
           //econds x = 5;
            ui->lab->setText(numoutTest);
            ui->lab->updatesEnabled();
            ui->lab->repaint();

            qApp->processEvents();
            //QApplication::prprocessEvents();
            numoutTest.clear(); numoutTest ="";
            //sleep_until(system_clock::now() + seconds(1));


 }


}


MainWindow::~MainWindow()
{
    delete ui;
}
void MainWindow::creatNum(QString numoutTest){
  //ui->lab->setStyleSheet("QLabel { background-color : black; color : white; }");
    ui->lab->setText(numoutTest);
}
