#ifndef UPDATEOUTPUTNUM_H
#define UPDATEOUTPUTNUM_H

#include <QWidget>

namespace Ui {
class updateOutputNum;
}

class updateOutputNum : public QWidget
{
    Q_OBJECT

public:
    explicit updateOutputNum(QWidget *parent = nullptr);
    ~updateOutputNum();
    void scaleToScreen();

protected:
    void changeEvent(QEvent* event) override;
public slots:
    void on_digitsOutPut_windowIconTextChanged(const QString &iconText);

private:
    Ui::updateOutputNum *ui;
};

#endif // UPDATEOUTPUTNUM_H
