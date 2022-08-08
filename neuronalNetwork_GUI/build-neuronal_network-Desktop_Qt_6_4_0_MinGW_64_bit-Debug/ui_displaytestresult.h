/********************************************************************************
** Form generated from reading UI file 'displaytestresult.ui'
**
** Created by: Qt User Interface Compiler version 6.4.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DISPLAYTESTRESULT_H
#define UI_DISPLAYTESTRESULT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DisplayTestResult
{
public:
    QVBoxLayout *verticalLayout;
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_7;
    QLabel *machinAnswerLabel;
    QLabel *accumersyLabel;
    QVBoxLayout *verticalLayout_9;
    QProgressBar *answerprozentProgressbar;
    QPushButton *setNextNum;
    QVBoxLayout *verticalLayout_8;
    QLabel *drawNextdigit;

    void setupUi(QWidget *DisplayTestResult)
    {
        if (DisplayTestResult->objectName().isEmpty())
            DisplayTestResult->setObjectName("DisplayTestResult");
        DisplayTestResult->resize(990, 674);
        DisplayTestResult->setMaximumSize(QSize(16777215, 16777211));
        DisplayTestResult->setWindowOpacity(1.000000000000000);
        verticalLayout = new QVBoxLayout(DisplayTestResult);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(-1, 69, -1, -1);
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        gridLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        gridLayout->setHorizontalSpacing(39);
        gridLayout->setVerticalSpacing(6);
        gridLayout->setContentsMargins(33, 48, 60, 74);
        verticalLayout_7 = new QVBoxLayout();
        verticalLayout_7->setObjectName("verticalLayout_7");
        verticalLayout_7->setContentsMargins(-1, -1, -1, 10);
        machinAnswerLabel = new QLabel(DisplayTestResult);
        machinAnswerLabel->setObjectName("machinAnswerLabel");
        machinAnswerLabel->setMinimumSize(QSize(250, 50));
        machinAnswerLabel->setMaximumSize(QSize(250, 50));
        machinAnswerLabel->setStyleSheet(QString::fromUtf8(" font-family: \"Segoe UI\";\n"
" font-size: 13pt;\n"
"   border: 1px solid;\n"
"  border-color: #404040;\n"
"    border-radius: 12px; \n"
"    padding-right: 12px; \n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"    padding-bottom: 5px;\n"
"    background: #000000;\n"
"    color: white;\n"
"    font: bold;\n"
"    width: 64px;"));

        verticalLayout_7->addWidget(machinAnswerLabel, 0, Qt::AlignBottom);

        accumersyLabel = new QLabel(DisplayTestResult);
        accumersyLabel->setObjectName("accumersyLabel");
        accumersyLabel->setMinimumSize(QSize(80, 45));
        accumersyLabel->setMaximumSize(QSize(280, 50));
        accumersyLabel->setStyleSheet(QString::fromUtf8(" font-family: \"Segoe UI\";\n"
" font-size: 13pt;\n"
"   border: 1px solid;\n"
"  border-color: #404040;\n"
"    border-radius: 12px; \n"
"    padding-right: 12px; \n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"    padding-bottom: 5px;\n"
"    background: #000000;\n"
"    color: white;\n"
"    font: bold;\n"
"    width: 64px;"));

        verticalLayout_7->addWidget(accumersyLabel);


        gridLayout->addLayout(verticalLayout_7, 21, 2, 1, 1);

        verticalLayout_9 = new QVBoxLayout();
        verticalLayout_9->setObjectName("verticalLayout_9");
        verticalLayout_9->setContentsMargins(-1, -1, -1, 12);
        answerprozentProgressbar = new QProgressBar(DisplayTestResult);
        answerprozentProgressbar->setObjectName("answerprozentProgressbar");
        answerprozentProgressbar->setMinimumSize(QSize(80, 45));
        answerprozentProgressbar->setStyleSheet(QString::fromUtf8("QProgressBar{\n"
"background: qradialgradient(spread:pad, cx:0.5, cy:0.5, radius:0.5, fx:0.5, fy:0.5, stop:0 rgba(139, 255, 99, 70), stop:0.35 rgba(255, 188, 188, 80), stop:0.4 rgba(255, 162, 162, 80), stop:0.425 rgba(255, 132, 132, 156), stop:0.44 rgba(252, 128, 128, 80), stop:1 rgba(255, 255, 255, 0));\n"
"color: rgb(255, 255, 255);\n"
"border-style: solid;\n"
"border-radius: 50px;\n"
"text-align: center;\n"
"}\n"
"QProgressBar::chunk{\n"
"	color: rgb(53, 132, 228);\n"
"	background: qlineargradient(spread:pad, x1:0, y1:0, x2:1, y2:0, stop:0 rgba(101, 158, 51, 117), stop:1 rgba(255, 255, 255, 255));\n"
"\n"
"}"));
        answerprozentProgressbar->setValue(24);

        verticalLayout_9->addWidget(answerprozentProgressbar, 0, Qt::AlignBottom);


        gridLayout->addLayout(verticalLayout_9, 21, 3, 1, 1);

        setNextNum = new QPushButton(DisplayTestResult);
        setNextNum->setObjectName("setNextNum");
        setNextNum->setMinimumSize(QSize(50, 50));
        setNextNum->setStyleSheet(QString::fromUtf8("QPushButton{\n"
"    font-family: \"Segoe UI\";\n"
"    font-size: 12pt;\n"
"    border: 1px solid;\n"
"  border-color: #43093D;\n"
"    border-radius: 12px; \n"
"    padding-right: 12px; \n"
"    padding-left: 10px;\n"
"    padding-top: 5px;\n"
"    padding-bottom: 5px;\n"
"    background: rgb(76, 55, 158);\n"
"    color: white;\n"
"    font: bold;\n"
"    width: 64px;\n"
"\n"
"}\n"
"QPushButton:hover {\n"
"    border: 1px solid;\n"
"    border-radius: 12px;\n"
"  background: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:focus {\n"
"    border: 2px solid;\n"
"    border-color: #43093D;\n"
"}\n"
"QPushButton:pressed{\n"
"    background: rgb(52, 113, 173);\n"
"}\n"
"QPushButton:disabled {\n"
"    color: #800080;\n"
"    border-color: #800080;\n"
"    background: #800080;\n"
"}"));

        gridLayout->addWidget(setNextNum, 26, 0, 1, 1);

        verticalLayout_8 = new QVBoxLayout();
        verticalLayout_8->setObjectName("verticalLayout_8");

        gridLayout->addLayout(verticalLayout_8, 20, 3, 1, 1);

        drawNextdigit = new QLabel(DisplayTestResult);
        drawNextdigit->setObjectName("drawNextdigit");
        drawNextdigit->setMinimumSize(QSize(300, 400));
        drawNextdigit->setMaximumSize(QSize(300, 400));
        QFont font;
        font.setFamilies({QString::fromUtf8("Cantarell")});
        font.setPointSize(11);
        font.setBold(false);
        font.setItalic(false);
        drawNextdigit->setFont(font);
        drawNextdigit->setStyleSheet(QString::fromUtf8("color:white;\n"
"background: black;\n"
"border-radius:18px;\n"
"font: 11pt \"Cantarell\";"));

        gridLayout->addWidget(drawNextdigit, 21, 0, 1, 1, Qt::AlignVCenter);


        verticalLayout->addLayout(gridLayout);


        retranslateUi(DisplayTestResult);

        QMetaObject::connectSlotsByName(DisplayTestResult);
    } // setupUi

    void retranslateUi(QWidget *DisplayTestResult)
    {
        DisplayTestResult->setWindowTitle(QCoreApplication::translate("DisplayTestResult", "Form", nullptr));
#if QT_CONFIG(statustip)
        machinAnswerLabel->setStatusTip(QString());
#endif // QT_CONFIG(statustip)
#if QT_CONFIG(whatsthis)
        machinAnswerLabel->setWhatsThis(QCoreApplication::translate("DisplayTestResult", "Machine Answer", "Machine Answer"));
#endif // QT_CONFIG(whatsthis)
#if QT_CONFIG(accessibility)
        machinAnswerLabel->setAccessibleName(QString());
#endif // QT_CONFIG(accessibility)
        machinAnswerLabel->setText(QCoreApplication::translate("DisplayTestResult", "Machine Answer", nullptr));
        accumersyLabel->setText(QCoreApplication::translate("DisplayTestResult", "Accumulated Accuracy", nullptr));
        setNextNum->setText(QCoreApplication::translate("DisplayTestResult", "Start show", nullptr));
        drawNextdigit->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class DisplayTestResult: public Ui_DisplayTestResult {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DISPLAYTESTRESULT_H
