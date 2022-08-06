#include "progressloading.h"
#include "ui_progressloading.h"

ProgressLoading::ProgressLoading(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProgressLoading)
{
    ui->setupUi(this);
}

ProgressLoading::~ProgressLoading()
{
    delete ui;
}



