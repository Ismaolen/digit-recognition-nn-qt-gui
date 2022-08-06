/********************************************************************************
** Form generated from reading UI file 'testwithcostumsetting.ui'
**
** Created by: Qt User Interface Compiler version 6.4.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TESTWITHCOSTUMSETTING_H
#define UI_TESTWITHCOSTUMSETTING_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_testWithCostumSetting
{
public:
    QPushButton *pushButton;
    QLineEdit *lineEdit;
    QLineEdit *lineEdit_2;
    QLineEdit *lineEdit_3;
    QLineEdit *lineEdit_4;

    void setupUi(QWidget *testWithCostumSetting)
    {
        if (testWithCostumSetting->objectName().isEmpty())
            testWithCostumSetting->setObjectName("testWithCostumSetting");
        testWithCostumSetting->resize(752, 439);
        testWithCostumSetting->setStyleSheet(QString::fromUtf8("background-color: rgb(61, 56, 70);"));
        pushButton = new QPushButton(testWithCostumSetting);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(250, 180, 201, 51));
        pushButton->setStyleSheet(QString::fromUtf8("font: 700 12pt \"DejaVu Sans\";\n"
"background-color: rgb(59, 32, 60);"));
        lineEdit = new QLineEdit(testWithCostumSetting);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setGeometry(QRect(30, 120, 141, 31));
        QPalette palette;
        QBrush brush(QColor(61, 56, 70, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Button, brush);
        QBrush brush1(QColor(0, 0, 0, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Text, brush1);
        palette.setBrush(QPalette::Active, QPalette::Base, brush);
        palette.setBrush(QPalette::Active, QPalette::Window, brush);
        QBrush brush2(QColor(246, 245, 244, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::HighlightedText, brush2);
        palette.setBrush(QPalette::Inactive, QPalette::Button, brush);
        QBrush brush3(QColor(231, 231, 231, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Inactive, QPalette::Text, brush3);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush);
        palette.setBrush(QPalette::Inactive, QPalette::Window, brush);
        palette.setBrush(QPalette::Inactive, QPalette::HighlightedText, brush3);
        palette.setBrush(QPalette::Disabled, QPalette::Button, brush);
        QBrush brush4(QColor(255, 255, 255, 127));
        brush4.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Disabled, QPalette::Text, brush4);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush);
        palette.setBrush(QPalette::Disabled, QPalette::Window, brush);
        palette.setBrush(QPalette::Disabled, QPalette::HighlightedText, brush3);
        lineEdit->setPalette(palette);
        lineEdit_2 = new QLineEdit(testWithCostumSetting);
        lineEdit_2->setObjectName("lineEdit_2");
        lineEdit_2->setGeometry(QRect(360, 120, 141, 31));
        lineEdit_3 = new QLineEdit(testWithCostumSetting);
        lineEdit_3->setObjectName("lineEdit_3");
        lineEdit_3->setGeometry(QRect(530, 120, 151, 31));
        lineEdit_4 = new QLineEdit(testWithCostumSetting);
        lineEdit_4->setObjectName("lineEdit_4");
        lineEdit_4->setGeometry(QRect(200, 120, 141, 31));
        lineEdit_4->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));

        retranslateUi(testWithCostumSetting);

        QMetaObject::connectSlotsByName(testWithCostumSetting);
    } // setupUi

    void retranslateUi(QWidget *testWithCostumSetting)
    {
        testWithCostumSetting->setWindowTitle(QCoreApplication::translate("testWithCostumSetting", "Form", nullptr));
        pushButton->setText(QCoreApplication::translate("testWithCostumSetting", "Register data", nullptr));
        lineEdit_4->setPlaceholderText(QString());
    } // retranslateUi

};

namespace Ui {
    class testWithCostumSetting: public Ui_testWithCostumSetting {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TESTWITHCOSTUMSETTING_H
