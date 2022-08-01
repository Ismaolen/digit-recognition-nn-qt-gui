#include "mainwindow.h"

#include <QApplication>
#include "Reader.h"
#include "Network.h"
#include "UI.h"

int main(int argc, char *argv[])
{



    QApplication a(argc, argv);
    MainWindow w;
    w.show();

    return a.exec();
}
