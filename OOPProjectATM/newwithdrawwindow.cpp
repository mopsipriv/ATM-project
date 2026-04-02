#include "newwithdrawwindow.h"
#include "ui_newwithdrawwindow.h"
#include "newoperationwindow.h"

newWithdrawWindow::newWithdrawWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newWithdrawWindow)
{
    ui->setupUi(this);
    ui->frame->hide();
}

newWithdrawWindow::~newWithdrawWindow()
{
    delete ui;
}

void newWithdrawWindow::on_twentyButton_clicked()
{

}


void newWithdrawWindow::on_fortyButton_clicked()
{

}


void newWithdrawWindow::on_fiftyButton_clicked()
{

}


void newWithdrawWindow::on_hundredButton_clicked()
{

}


void newWithdrawWindow::on_anotherButton_clicked()
{
    ui->frame->show();
}


void newWithdrawWindow::on_cancelButton_clicked()
{

}


void newWithdrawWindow::on_continueButton_clicked()
{

}

