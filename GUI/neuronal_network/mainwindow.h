
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void released();
public slots:
    void creatNum(QString numoutTest);
private:
    Ui::MainWindow *ui;
};
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#endif // MAINWINDOW_H
