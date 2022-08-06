#ifndef DISPLAYTESTRESULT_H
#define DISPLAYTESTRESULT_H

#include <QWidget>
#include "progressloading.h"
#include <QProgressBar>
#include <QApplication>
namespace Ui {
class DisplayTestResult;
}

class DisplayTestResult : public QWidget
{
    Q_OBJECT

public:
    explicit DisplayTestResult(QWidget *parent = nullptr, ProgressLoading * progress = nullptr, int defualtOrCustom = 1
                                , int hiddenNum = 30, float learingRate = 1, int numTest = 1000);
    ~DisplayTestResult();
// hiddenNum , learningrate,
private slots:
    void on_setNextNum_clicked();
private:
    QStringList outPutNum;
    int numPosition = 0;
    QStringList machinAsnwer;
    QList<float> correctinProzent;
    Ui::DisplayTestResult *ui;

};

#endif // DISPLAYTESTRESULT_H
