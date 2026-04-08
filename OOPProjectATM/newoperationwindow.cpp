#include "newoperationwindow.h"
#include "ui_newoperationwindow.h"
#include "newwithdrawwindow.h"
#include "newdepositwindow.h"


newOperationWindow::newOperationWindow(QString &token,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newOperationWindow), m_token(token)
{
    ui->setupUi(this);


    ui->stackedWidget->setCurrentIndex(1); // avaa heti debit vai credit
}

newOperationWindow::~newOperationWindow()
{
    delete ui;
}

void newOperationWindow::on_chooseDebitBtn_clicked()
{
    accType = "debit";
    ui->stackedWidget->setCurrentIndex(0); // vaihtaa sivun deposit withdraw ikkunaan
}


void newOperationWindow::on_chooseCreditBtn_clicked()
{
    accType = "credit";
    ui->stackedWidget->setCurrentIndex(0); // vaihtaa sivun deposit withdraw ikkunaan
}


void newOperationWindow::on_WithdrawBtn_clicked()
{

    newWithdrawWindow *withdrawWin = new newWithdrawWindow(m_token);
    //withdrawWin->setAccType(this->accType);
    withdrawWin->show();
    this->hide();

}


void newOperationWindow::on_DepositBtn_clicked()
{

    newDepositWindow *depositWin = new newDepositWindow();
    //depositWin->setAccType(this->accType);
    depositWin->show();
    this->hide();

}

void newOperationWindow::setAccType(QString type)
{
    accType = type;
}
