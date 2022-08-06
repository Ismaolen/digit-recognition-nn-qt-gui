/********************************************************************************
** Form generated from reading UI file 'menu.ui'
**
** Created by: Qt User Interface Compiler version 6.4.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MENU_H
#define UI_MENU_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_menu
{
public:
    QVBoxLayout *verticalLayout;
    QPushButton *startDefualtTestDate;
    QPushButton *programExit;
    QPushButton *startCostumTestData;

    void setupUi(QWidget *menu)
    {
        if (menu->objectName().isEmpty())
            menu->setObjectName("menu");
        menu->resize(1250, 569);
        verticalLayout = new QVBoxLayout(menu);
        verticalLayout->setObjectName("verticalLayout");
        startDefualtTestDate = new QPushButton(menu);
        startDefualtTestDate->setObjectName("startDefualtTestDate");
        startDefualtTestDate->setMinimumSize(QSize(0, 60));
        startDefualtTestDate->setMaximumSize(QSize(16777215, 16777215));
        startDefualtTestDate->setStyleSheet(QString::fromUtf8("background-color: rgb(94, 92, 100);"));

        verticalLayout->addWidget(startDefualtTestDate);

        programExit = new QPushButton(menu);
        programExit->setObjectName("programExit");
        programExit->setMinimumSize(QSize(0, 60));
        programExit->setStyleSheet(QString::fromUtf8("background-color: rgb(94, 92, 100);"));

        verticalLayout->addWidget(programExit);

        startCostumTestData = new QPushButton(menu);
        startCostumTestData->setObjectName("startCostumTestData");
        startCostumTestData->setMinimumSize(QSize(0, 60));
        startCostumTestData->setMaximumSize(QSize(16777215, 16777215));
        startCostumTestData->setStyleSheet(QString::fromUtf8("background-color: rgb(94, 92, 100);"));

        verticalLayout->addWidget(startCostumTestData);


        retranslateUi(menu);

        QMetaObject::connectSlotsByName(menu);
    } // setupUi

    void retranslateUi(QWidget *menu)
    {
        menu->setWindowTitle(QCoreApplication::translate("menu", "Form", nullptr));
        startDefualtTestDate->setText(QCoreApplication::translate("menu", "Start digits recongtion with defualt setting", nullptr));
        programExit->setText(QCoreApplication::translate("menu", "Qouit Program", nullptr));
        startCostumTestData->setText(QCoreApplication::translate("menu", "Start digits recongtion with costum setting", nullptr));
    } // retranslateUi

};

namespace Ui {
    class menu: public Ui_menu {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MENU_H
