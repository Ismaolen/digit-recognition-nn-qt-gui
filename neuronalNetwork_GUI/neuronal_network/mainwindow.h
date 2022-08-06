#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "displaytestresult.h"
#include "testwithcostumsetting.h"
#include <QMainWindow>
#include <QTimer>
#include <QLabel>
#include <QTextStream>
#include <vector>
#include "progressloading.h"
#include <QProgressDialog>
using namespace std;
QT_BEGIN_NAMESPACE

namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public: 
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_startDefualtTestDate_clicked();

    void on_startCostumTestData_clicked();

    void on_programExit_clicked();


private:

    Ui::MainWindow *ui;
    DisplayTestResult *testResult;
    testWithCostumSetting *costum;
    ProgressLoading * progress;

    //QProgressBar *progress;
};



#endif // MAINWINDOW_H
