#ifndef NEWWITHDRAWWINDOW_H
#define NEWWITHDRAWWINDOW_H

#include "newoperationwindow.h"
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

private slots:
    void on_twentyButton_clicked();

    void on_fortyButton_clicked();

    void on_fiftyButton_clicked();

    void on_hundredButton_clicked();

    void on_anotherButton_clicked();

    void on_cancelButton_clicked();

    void on_continueButton_clicked();

private:
    Ui::newWithdrawWindow *ui;
};

#endif // NEWWITHDRAWWINDOW_H
