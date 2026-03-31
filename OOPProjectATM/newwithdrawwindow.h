#ifndef NEWWITHDRAWWINDOW_H
#define NEWWITHDRAWWINDOW_H

#include <QWidget>

namespace Ui {
class newWithdrawWindow;
}

class newWithdrawWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newWithdrawWindow(QWidget *parent = nullptr);
    ~newWithdrawWindow();

private:
    Ui::newWithdrawWindow *ui;
};

#endif // NEWWITHDRAWWINDOW_H
