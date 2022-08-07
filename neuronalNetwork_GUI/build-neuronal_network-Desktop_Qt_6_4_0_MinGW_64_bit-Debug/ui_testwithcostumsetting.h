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
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_testWithCostumSetting
{
public:
    QVBoxLayout *verticalLayout_2;
    QFrame *frame;
    QVBoxLayout *verticalLayout_3;
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout_2;
    QLineEdit *hiddenLineEdit;
    QLineEdit *learnRatLineEdit;
    QLineEdit *numTestLineEidit;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_5;
    QHBoxLayout *horizontalLayout_7;
    QLabel *label;
    QHBoxLayout *horizontalLayout_4;
    QPushButton *registerDataButton;

    void setupUi(QWidget *testWithCostumSetting)
    {
        if (testWithCostumSetting->objectName().isEmpty())
            testWithCostumSetting->setObjectName("testWithCostumSetting");
        testWithCostumSetting->resize(1240, 653);
        testWithCostumSetting->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_2 = new QVBoxLayout(testWithCostumSetting);
        verticalLayout_2->setObjectName("verticalLayout_2");
        frame = new QFrame(testWithCostumSetting);
        frame->setObjectName("frame");
        frame->setMinimumSize(QSize(80, 80));
        frame->setMaximumSize(QSize(16777215, 16777215));
        frame->setStyleSheet(QString::fromUtf8("QFrame{	\n"
"background:rgba(0,0,0,0.8);\n"
"border-radius:15px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"\n"
"\n"
""));
        frame->setFrameShape(QFrame::NoFrame);
        frame->setFrameShadow(QFrame::Plain);
        verticalLayout_3 = new QVBoxLayout(frame);
        verticalLayout_3->setObjectName("verticalLayout_3");
        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        gridLayout->setSizeConstraint(QLayout::SetMinAndMaxSize);
        gridLayout->setHorizontalSpacing(39);
        gridLayout->setVerticalSpacing(5);
        gridLayout->setContentsMargins(33, 100, 33, 117);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(25);
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        horizontalLayout_2->setContentsMargins(0, 0, 0, 14);
        hiddenLineEdit = new QLineEdit(frame);
        hiddenLineEdit->setObjectName("hiddenLineEdit");
        hiddenLineEdit->setStyleSheet(QString::fromUtf8("QLineEdit\n"
"{\n"
"	background:transparent;\n"
"	border:none;\n"
"color:white;\n"
"	border-bottom:1px solid #717072;\n"
"font-size:24px;\n"
"}"));
        hiddenLineEdit->setText(QString::fromUtf8(""));
        hiddenLineEdit->setCursorPosition(0);
        hiddenLineEdit->setCursorMoveStyle(Qt::VisualMoveStyle);
        hiddenLineEdit->setClearButtonEnabled(false);

        horizontalLayout_2->addWidget(hiddenLineEdit);

        learnRatLineEdit = new QLineEdit(frame);
        learnRatLineEdit->setObjectName("learnRatLineEdit");
        learnRatLineEdit->setStyleSheet(QString::fromUtf8("QLineEdit\n"
"{\n"
"	background:transparent;\n"
"	border:none;\n"
"	color:white;\n"
"	border-bottom:1px solid #717072;\n"
"font-size:24px;\n"
"}"));

        horizontalLayout_2->addWidget(learnRatLineEdit);

        numTestLineEidit = new QLineEdit(frame);
        numTestLineEidit->setObjectName("numTestLineEidit");
        numTestLineEidit->setStyleSheet(QString::fromUtf8("QLineEdit\n"
"{\n"
"	background:transparent;\n"
"	border:none;\n"
"color:white;\n"
"	border-bottom:1px solid #717072;\n"
"font-size:24px;\n"
"}"));

        horizontalLayout_2->addWidget(numTestLineEidit);


        gridLayout->addLayout(horizontalLayout_2, 3, 1, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(9);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        verticalLayout->setContentsMargins(0, 20, 9, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(25);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setSizeConstraint(QLayout::SetDefaultConstraint);
        horizontalLayout->setContentsMargins(-1, 50, -1, 0);
        label_2 = new QLabel(frame);
        label_2->setObjectName("label_2");
        label_2->setStyleSheet(QString::fromUtf8("	color:white;\n"
"	background:transparent;\n"
"font-size:24px;"));

        horizontalLayout->addWidget(label_2);

        label_3 = new QLabel(frame);
        label_3->setObjectName("label_3");
        label_3->setStyleSheet(QString::fromUtf8("\n"
"	color:white;\n"
"	background:transparent;\n"
"font-size:24px;"));

        horizontalLayout->addWidget(label_3);

        label_5 = new QLabel(frame);
        label_5->setObjectName("label_5");
        label_5->setStyleSheet(QString::fromUtf8("\n"
"	color:white;\n"
"	background:transparent;\n"
"font-size:24px;"));

        horizontalLayout->addWidget(label_5);


        verticalLayout->addLayout(horizontalLayout);


        gridLayout->addLayout(verticalLayout, 2, 1, 1, 1);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        label = new QLabel(frame);
        label->setObjectName("label");
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(label->sizePolicy().hasHeightForWidth());
        label->setSizePolicy(sizePolicy);
        label->setMinimumSize(QSize(0, 0));
        label->setMaximumSize(QSize(16777215, 16777215));
        label->setFocusPolicy(Qt::NoFocus);
        label->setStyleSheet(QString::fromUtf8("font: 800 18pt \"Cantarell\";\n"
"color:white;\n"
"background:transparent;"));
        label->setAlignment(Qt::AlignCenter);

        horizontalLayout_7->addWidget(label);


        gridLayout->addLayout(horizontalLayout_7, 0, 1, 1, 1);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setObjectName("horizontalLayout_4");
        registerDataButton = new QPushButton(frame);
        registerDataButton->setObjectName("registerDataButton");
        registerDataButton->setMinimumSize(QSize(400, 40));
        registerDataButton->setMaximumSize(QSize(400, 40));
        registerDataButton->setStyleSheet(QString::fromUtf8("QPushButton\n"
"{\n"
"	background:red;\n"
"	border-radius: 60px;\n"
"}\n"
"QPushButton\n"
"{\n"
"color:white;\n"
"border-radius:15px;\n"
"font: 800 14pt\n"
"}\n"
"QPushButton:hover\n"
"{\n"
"color:#333;\n"
"border-radius:15px;\n"
"background: #49ebff;\n"
"}\n"
""));

        horizontalLayout_4->addWidget(registerDataButton);


        gridLayout->addLayout(horizontalLayout_4, 24, 1, 1, 1);


        verticalLayout_3->addLayout(gridLayout);


        verticalLayout_2->addWidget(frame);


        retranslateUi(testWithCostumSetting);

        QMetaObject::connectSlotsByName(testWithCostumSetting);
    } // setupUi

    void retranslateUi(QWidget *testWithCostumSetting)
    {
        testWithCostumSetting->setWindowTitle(QCoreApplication::translate("testWithCostumSetting", "Form", nullptr));
        hiddenLineEdit->setInputMask(QString());
        hiddenLineEdit->setPlaceholderText(QCoreApplication::translate("testWithCostumSetting", "num Hidden (1 ..... 100)", nullptr));
        learnRatLineEdit->setText(QString());
        learnRatLineEdit->setPlaceholderText(QCoreApplication::translate("testWithCostumSetting", "Learning rate (0.0 ..... 9.9)", nullptr));
        numTestLineEidit->setText(QString());
        numTestLineEidit->setPlaceholderText(QCoreApplication::translate("testWithCostumSetting", "num tests (1000 ..... 60000)", nullptr));
        label_2->setText(QCoreApplication::translate("testWithCostumSetting", "num Hidden", nullptr));
        label_3->setText(QCoreApplication::translate("testWithCostumSetting", "Learning rate", nullptr));
        label_5->setText(QCoreApplication::translate("testWithCostumSetting", "num tests", nullptr));
        label->setText(QCoreApplication::translate("testWithCostumSetting", "Custom data", nullptr));
        registerDataButton->setText(QCoreApplication::translate("testWithCostumSetting", "Register data", nullptr));
    } // retranslateUi

};

namespace Ui {
    class testWithCostumSetting: public Ui_testWithCostumSetting {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TESTWITHCOSTUMSETTING_H
