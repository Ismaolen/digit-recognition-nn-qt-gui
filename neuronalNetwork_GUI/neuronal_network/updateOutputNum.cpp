#include "updateOutputNum.h"
#include "ui_updateOutputNum.h"

updateOutputNum::updateOutputNum(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::updateOutputNum)
{
    ui->setupUi(this);

}

updateOutputNum::~updateOutputNum()
{
    delete ui;
}

void updateOutputNum::scaleToScreen()
{

    QFont labelAndCheckBoxFont = ui->digitsOutPut->font();
    labelAndCheckBoxFont.setPointSize(labelAndCheckBoxFont.pointSize()* property("heightFactor").toReal());
    ui->digitsOutPut->setFont(labelAndCheckBoxFont);
}

void updateOutputNum::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
}

void updateOutputNum::on_digitsOutPut_windowIconTextChanged(const QString &iconText)
{
    ui->digitsOutPut->setText(iconText);

}

