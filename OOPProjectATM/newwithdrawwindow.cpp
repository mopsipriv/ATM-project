#include "newwithdrawwindow.h"
#include "ui_newwithdrawwindow.h"

newWithdrawWindow::newWithdrawWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newWithdrawWindow)
{
    ui->setupUi(this);
}

newWithdrawWindow::~newWithdrawWindow()
{
    delete ui;
}
