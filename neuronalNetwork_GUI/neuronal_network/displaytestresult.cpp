#include "displaytestresult.h"
#include "qscrollbar.h"
#include "ui_displaytestresult.h"
#include <QTextStream>
#include <QLabel>
#include "Reader.h"
#include "Network.h"
#include "UI.h"
#include "ui_progressloading.h"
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
#include <QScrollArea>
DisplayTestResult::DisplayTestResult(QWidget *parent, ProgressLoading * progress, int defualtOrCustom, int hiddenNum, float learingRate, int numTest) :
    QWidget(parent),
    ui(new Ui::DisplayTestResult)
{
    ui->setupUi(this);
    if(defualtOrCustom == 1)
    {
        progress->setVisible(true);
        //https://www.youtube.com/watch?v=D2x6Cvic0fQ
        progress->ui->progressLoading->reset();
        progress->ui->progressLoading->setRange(0, 1300+numTest);
        progress->ui->progressLoading->show();

        progress->ui->triningDataTextBrowser->setVisible(true);
        progress->ui->triningDataTextBrowser->show();



        UI ziffererkennung;
        int progressValue = 0;
        Reader images, labels, testImages, testLabels;
        ziffererkennung.fileRead(images, labels, testImages, testLabels);
        progressValue +=300;
        progress->ui->progressLoading->setValue(progressValue);
        qApp->processEvents();

        Network *network1 = ziffererkennung.defNetworkDeminsion(1, hiddenNum);
        int miniBatchSize1 = 10;
        ziffererkennung.trining(numTest, miniBatchSize1, learingRate, *network1, images, labels, progressValue, progress);

        int correct(0);
        int f = 0;
        for (int m = 0; m < 1000; m++)
        {
            QString numoutTest = "";
            for (int i = 0; i < 784; i++) {
                network1->setInputValue(testImages.getPixel(m * 784 + i), i);
                if(i > 83 && (i < 700)){
                f++;
                    if (testImages.getPixel(m * 784 + i) == 0) {
                            numoutTest += ".  ";

                    }
                    else if (testImages.getPixel(m * 784 + i) != 0) {
                            numoutTest+= "X ";
                    }
                    if (f == 28) {
                            f = 0;
                            numoutTest += "\n";
                    }
                }
            }
            outPutNum += numoutTest;
            network1->think();
            network1->findRightAnswerAndCost(testLabels.getLabel(m));
            correct += network1->ist_richtig();
            machinAsnwer += "Machines Answer : " + QString::number(network1->getAntwort());
            correctinProzent.push_back((100 * ((float) (correct) / (float) (m + 1))));
            //usleep(20000); its work becuse a priorty of progress is hiver than DisplayTestResult
            progress->ui->progressLoading->setValue(progressValue++);
            qApp->processEvents();
        }

        progress->ui->triningDataTextBrowser->hide();
        progress->ui->progressLoading->hide();
        progress->ui->label->hide();
    }
    if(defualtOrCustom == 2){
        progress->setVisible(true);
        //https://www.youtube.com/watch?v=D2x6Cvic0fQ
        progress->ui->progressLoading->reset();
        progress->ui->progressLoading->setRange(0, 1300+numTest);
        progress->ui->progressLoading->show();

        progress->ui->triningDataTextBrowser->setVisible(true);
        progress->ui->triningDataTextBrowser->show();



        UI ziffererkennung;
        int progressValue = 0;
        Reader images, labels, testImages, testLabels;
        ziffererkennung.fileRead(images, labels, testImages, testLabels);
        progress->ui->progressLoading->setValue(300);
        qApp->processEvents();

        Network *network1 = ziffererkennung.defNetworkDeminsion(1, hiddenNum);
        int miniBatchSize1 = 10;
        ziffererkennung.trining(numTest, miniBatchSize1, learingRate, *network1, images, labels, progressValue, progress);

        int correct(0);
        int f = 0;
        for (int m = 0; m < 1000; m++)
        {
            QString numoutTest = "";
            for (int i = 0; i < 784; i++) {
                network1->setInputValue(testImages.getPixel(m * 784 + i), i);
                if(i > 83 && (i < 700)){
                f++;
                    if (testImages.getPixel(m * 784 + i) == 0) {
                        numoutTest += ".  ";
                    }
                    else if (testImages.getPixel(m * 784 + i) != 0) {
                            //numoutTest+= "X ";
                            numoutTest+= "<font style='color:#0000FF;'>X </font>";

                    }
                    if (f == 28) {
                            f = 0;
                            numoutTest += "\n";
                    }
                }
            }
            outPutNum += numoutTest;
            network1->think();
            network1->findRightAnswerAndCost(testLabels.getLabel(m));
            correct += network1->ist_richtig();
            machinAsnwer += "Machines Answer : " + QString::number(network1->getAntwort());
            correctinProzent.push_back((100 * ((float) (correct) / (float) (m + 1))));
            //usleep(20000); its work becuse a priorty of progress is hiver than DisplayTestResult
            progress->ui->progressLoading->setValue(m+500);
            qApp->processEvents();
        }

        progress->ui->triningDataTextBrowser->hide();
        progress->ui->progressLoading->hide();
        progress->ui->label->hide();
    }
}

DisplayTestResult::~DisplayTestResult()
{
    delete ui;
}



void DisplayTestResult::on_setNextNum_clicked()
{
    //https://stackoverflow.com/questions/22980644/qt-drawing-pixel-by-pixel-zoomed
    ui->drawNextdigit->setText(outPutNum[numPosition]);
    ui->drawNextdigit->text().append("\n\nhhhhhhhhhhhhhhhhhhhhhhhhhhhhh");
    //ui->accumersyLabel->setText("Accumulated Accuracy");



    ui->machinAnswerLabel->setText(machinAsnwer[numPosition]);


    ui->answerprozentProgressbar->setVisible(true);
    ui->answerprozentProgressbar->reset();
    ui->answerprozentProgressbar->setRange(0, 100);
    ui->answerprozentProgressbar->show();
    ui->answerprozentProgressbar->setValue(correctinProzent[numPosition]);

    //qDebug() << outPutNum[numPosition];
    numPosition++;

}



