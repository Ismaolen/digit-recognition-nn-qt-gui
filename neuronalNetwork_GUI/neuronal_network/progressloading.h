#ifndef PROGRESSLOADING_H
#define PROGRESSLOADING_H

#include <QWidget>

namespace Ui {
class ProgressLoading;
}

class ProgressLoading : public QWidget
{
    Q_OBJECT

public:
    explicit ProgressLoading(QWidget *parent = nullptr);
    ~ProgressLoading();
     Ui::ProgressLoading *ui;

private slots:


private:

};

#endif // PROGRESSLOADING_H
