/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QFrame *frame;
    QVBoxLayout *verticalLayout_2;
    QLabel *label;
    QPushButton *startCostumTestData;
    QPushButton *startDefualtTestDate;
    QPushButton *programExit;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1190, 684);
        MainWindow->setMinimumSize(QSize(0, 0));
        QFont font;
        font.setFamilies({QString::fromUtf8("century gothic")});
        MainWindow->setFont(font);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"font-family:century gothic;\n"
"font-size:24px;\n"
"background:url(/home/ismail/Desktop/9_Microprozesstechnik/images/neuronalNetwork.png);"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        frame = new QFrame(centralwidget);
        frame->setObjectName("frame");
        frame->setMinimumSize(QSize(0, 0));
        frame->setStyleSheet(QString::fromUtf8("background:rgba(0,0,0,0.8);\n"
"border-radius:15px;\n"
"\n"
"\n"
""));
        frame->setFrameShape(QFrame::StyledPanel);
        frame->setFrameShadow(QFrame::Raised);
        verticalLayout_2 = new QVBoxLayout(frame);
        verticalLayout_2->setSpacing(10);
        verticalLayout_2->setObjectName("verticalLayout_2");
        verticalLayout_2->setContentsMargins(50, 0, 50, 75);
        label = new QLabel(frame);
        label->setObjectName("label");
        label->setMinimumSize(QSize(80, 10));
        label->setMaximumSize(QSize(16777215, 75));
        label->setStyleSheet(QString::fromUtf8("color:white;\n"
"background:transparent;\n"
"font: 800 20pt \"Cantarell\";\n"
"\n"
"color: rgb(235, 226, 226);\n"
"\n"
""));
        label->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(label);

        startCostumTestData = new QPushButton(frame);
        startCostumTestData->setObjectName("startCostumTestData");
        startCostumTestData->setMinimumSize(QSize(0, 60));
        startCostumTestData->setMaximumSize(QSize(16777215, 16777215));
        startCostumTestData->setCursor(QCursor(Qt::ArrowCursor));
        startCostumTestData->setAcceptDrops(false);
        startCostumTestData->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"    font-family: \"Segoe UI\";\n"
"    font-size: 12pt;\n"
"    border: 1px solid;\n"
"  border-color: #43093D;\n"
"    border-radius: 12px; \n"
"    padding-right: 12px; \n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"    padding-bottom: 5px;\n"
"    background-color: rgb(76, 55, 158);\n"
"    color: white;\n"
"    font: bold;\n"
"    width: 64px;\n"
"\n"
"}\n"
"QPushButton:hover {\n"
"    border: 1px solid;\n"
"    border-radius: 12px;\n"
"  background-color: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:focus {\n"
"    outline-color: transparent;\n"
"    border: 2px solid;\n"
"    border-color: #43093D;\n"
"}\n"
"QPushButton:pressed{\n"
"    background-color: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:disabled {\n"
"    color: #800080;\n"
"    border-color: #800080;\n"
"    background-color: #800080;\n"
"}"));

        verticalLayout_2->addWidget(startCostumTestData);

        startDefualtTestDate = new QPushButton(frame);
        startDefualtTestDate->setObjectName("startDefualtTestDate");
        startDefualtTestDate->setMinimumSize(QSize(0, 60));
        startDefualtTestDate->setMaximumSize(QSize(16777215, 16777215));
        startDefualtTestDate->setCursor(QCursor(Qt::ArrowCursor));
        startDefualtTestDate->setAutoFillBackground(false);
        startDefualtTestDate->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"    font-family: \"Segoe UI\";\n"
"    font-size: 12pt;\n"
"    border: 1px solid;\n"
"    border-color: rgb(46, 103, 156);\n"
"    border-radius: 12px; \n"
"    padding-right: 12px; \n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"    padding-bottom: 5px;\n"
"    background-color: rgb(129, 28, 69);\n"
"    color: white;\n"
"    font: bold;\n"
"    width: 64px;\n"
"}\n"
"QPushButton:hover {\n"
"    border: 1px solid;\n"
"    border-radius: 12px;\n"
"  background-color: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:focus {\n"
"    outline-color: transparent;\n"
"    border: 2px solid;\n"
"    border-color: rgb(151, 195, 243);\n"
"}\n"
"QPushButton:pressed{\n"
"    background-color: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:disabled {\n"
"    color: #800080;\n"
"    border-color: #800080;\n"
"    background-color: #800080;\n"
"}"));
        startDefualtTestDate->setCheckable(false);

        verticalLayout_2->addWidget(startDefualtTestDate);

        programExit = new QPushButton(frame);
        programExit->setObjectName("programExit");
        programExit->setMinimumSize(QSize(0, 60));
        programExit->setCursor(QCursor(Qt::ArrowCursor));
        programExit->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"    font-family: \"Segoe UI\";\n"
"    font-size: 12pt;\n"
"    border: 1px solid;\n"
"    border-color: rgb(46, 103, 156);\n"
"    border-radius: 12px; \n"
"    padding-right: 12px; \n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"    padding-bottom: 5px;\n"
"    background-color: #34165A;\n"
"    color: white;\n"
"    font: bold;\n"
"    width: 64px;\n"
"}\n"
"QPushButton:hover {\n"
"    border: 1px solid;\n"
"    border-radius: 12px;\n"
"  background-color: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:focus {\n"
"    outline-color: transparent;\n"
"    border: 2px solid;\n"
"    border-color: rgb(151, 195, 243);\n"
"}\n"
"QPushButton:pressed{\n"
"    background-color: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:disabled {\n"
"    color: #800080;\n"
"    border-color: #800080;\n"
"    background-color: #800080;\n"
"}"));

        verticalLayout_2->addWidget(programExit);


        verticalLayout->addWidget(frame);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1190, 33));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
#if QT_CONFIG(tooltip)
        frame->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        label->setText(QCoreApplication::translate("MainWindow", "  Neuronal network", nullptr));
        startCostumTestData->setText(QCoreApplication::translate("MainWindow", "Start digits recongtion with costum setting", nullptr));
#if QT_CONFIG(tooltip)
        startDefualtTestDate->setToolTip(QString());
#endif // QT_CONFIG(tooltip)
        startDefualtTestDate->setText(QCoreApplication::translate("MainWindow", "Start digits recongtion with defualt setting", nullptr));
#if QT_CONFIG(statustip)
        programExit->setStatusTip(QString());
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(whatsthis)
        programExit->setWhatsThis(QCoreApplication::translate("MainWindow", "<html><head/><body><p>what is that</p></body></html>", nullptr));
#endif // QT_CONFIG(whatsthis)
        programExit->setText(QCoreApplication::translate("MainWindow", "Qouit Program", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
