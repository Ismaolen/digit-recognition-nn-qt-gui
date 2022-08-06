/********************************************************************************
** Form generated from reading UI file 'updateOutputNum.ui'
**
** Created by: Qt User Interface Compiler version 6.4.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_UPDATEOUTPUTNUM_H
#define UI_UPDATEOUTPUTNUM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_updateOutputNum
{
public:
    QWidget *verticalLayoutWidget;
    QVBoxLayout *verticalLayout;
    QLabel *digitsOutPut;

    void setupUi(QWidget *updateOutputNum)
    {
        if (updateOutputNum->objectName().isEmpty())
            updateOutputNum->setObjectName("updateOutputNum");
        updateOutputNum->resize(462, 392);
        verticalLayoutWidget = new QWidget(updateOutputNum);
        verticalLayoutWidget->setObjectName("verticalLayoutWidget");
        verticalLayoutWidget->setGeometry(QRect(10, 10, 302, 302));
        verticalLayout = new QVBoxLayout(verticalLayoutWidget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        digitsOutPut = new QLabel(verticalLayoutWidget);
        digitsOutPut->setObjectName("digitsOutPut");
        digitsOutPut->setMinimumSize(QSize(300, 300));
        digitsOutPut->setMaximumSize(QSize(300, 300));
        digitsOutPut->setWordWrap(true);

        verticalLayout->addWidget(digitsOutPut);


        retranslateUi(updateOutputNum);

        QMetaObject::connectSlotsByName(updateOutputNum);
    } // setupUi

    void retranslateUi(QWidget *updateOutputNum)
    {
        updateOutputNum->setWindowTitle(QCoreApplication::translate("updateOutputNum", "Form", nullptr));
        digitsOutPut->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class updateOutputNum: public Ui_updateOutputNum {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_UPDATEOUTPUTNUM_H
