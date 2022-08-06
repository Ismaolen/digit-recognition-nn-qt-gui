/********************************************************************************
** Form generated from reading UI file 'progressloading.ui'
**
** Created by: Qt User Interface Compiler version 6.4.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PROGRESSLOADING_H
#define UI_PROGRESSLOADING_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ProgressLoading
{
public:
    QVBoxLayout *verticalLayout;
    QTextBrowser *triningDataTextBrowser;
    QLabel *label;
    QProgressBar *progressLoading;

    void setupUi(QWidget *ProgressLoading)
    {
        if (ProgressLoading->objectName().isEmpty())
            ProgressLoading->setObjectName("ProgressLoading");
        ProgressLoading->resize(945, 691);
        verticalLayout = new QVBoxLayout(ProgressLoading);
        verticalLayout->setObjectName("verticalLayout");
        triningDataTextBrowser = new QTextBrowser(ProgressLoading);
        triningDataTextBrowser->setObjectName("triningDataTextBrowser");
        triningDataTextBrowser->setStyleSheet(QString::fromUtf8("background: #404040;\n"
"font: 12pt \"Cantarell\";\n"
"color: #FFFFFF;"));
        triningDataTextBrowser->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        triningDataTextBrowser->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);

        verticalLayout->addWidget(triningDataTextBrowser);

        label = new QLabel(ProgressLoading);
        label->setObjectName("label");
        label->setStyleSheet(QString::fromUtf8("font: 15pt \"Cantarell\";\n"
"color: white;\n"
""));

        verticalLayout->addWidget(label);

        progressLoading = new QProgressBar(ProgressLoading);
        progressLoading->setObjectName("progressLoading");
        progressLoading->setMinimumSize(QSize(50, 35));
        progressLoading->setMaximumSize(QSize(16777215, 16777215));
        progressLoading->setValue(24);

        verticalLayout->addWidget(progressLoading);


        retranslateUi(ProgressLoading);

        QMetaObject::connectSlotsByName(ProgressLoading);
    } // setupUi

    void retranslateUi(QWidget *ProgressLoading)
    {
        ProgressLoading->setWindowTitle(QCoreApplication::translate("ProgressLoading", "Form", nullptr));
        label->setText(QCoreApplication::translate("ProgressLoading", "Loading data ........", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ProgressLoading: public Ui_ProgressLoading {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PROGRESSLOADING_H
