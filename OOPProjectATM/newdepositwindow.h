#ifndef NEWDEPOSITWINDOW_H
#define NEWDEPOSITWINDOW_H

#include "newoperationwindow.h"
#include <QWidget>

namespace Ui {
class newDepositWindow;
}

class newDepositWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newDepositWindow(QWidget *parent = nullptr);
    ~newDepositWindow();

private:
    Ui::newDepositWindow *ui;
};

#endif // NEWDEPOSITWINDOW_H
