#include "newwithdrawwindow.h"
#include "ui_newwithdrawwindow.h"
#include "newoperationwindow.h"

newWithdrawWindow::newWithdrawWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newWithdrawWindow)
{
    ui->setupUi(this);
    ui->frame->hide();
    ui->frame_2->hide();
    ui->sumLabel->setText(QString::number(0));

}

newWithdrawWindow::~newWithdrawWindow()
{
    delete ui;
}

void newWithdrawWindow::setWithdrawSum(int sum)
{
    withDrawSum = sum;
}

void newWithdrawWindow::on_twentyButton_clicked()
{
    ui->frame_2->hide();
    withDrawSum = 20;
    ui->sumLabel->setText(QString::number(withDrawSum));

}


void newWithdrawWindow::on_fortyButton_clicked()
{
    ui->frame_2->hide();
    withDrawSum = 40;
    ui->sumLabel->setText(QString::number(withDrawSum));
}


void newWithdrawWindow::on_fiftyButton_clicked()
{
    ui->frame_2->hide();
    withDrawSum = 50;
    ui->sumLabel->setText(QString::number(withDrawSum));
}


void newWithdrawWindow::on_hundredButton_clicked()
{
    ui->frame_2->hide();
    withDrawSum = 100;
    ui->sumLabel->setText(QString::number(withDrawSum));
}


void newWithdrawWindow::on_anotherButton_clicked()
{
    ui->frame_2->show();
}


void newWithdrawWindow::on_cancelButton_clicked()
{

}


void newWithdrawWindow::on_continueButton_clicked()
{

}
/*
void newWithdrawWindow::setAccType(QString type) {
    accType = type;
}*/


void newWithdrawWindow::on_clearButton_clicked()
{
    withDrawSum = 0;
    ui->frame->hide();
    ui->sumLabel->setText(QString::number(withDrawSum));
    ui->sumEdit->setText(QString::number(withDrawSum));

}


void newWithdrawWindow::on_confirmSumButton_clicked()
{
    if(withDrawSum % 10 != 0){

        withDrawSum = ui->sumEdit->text().toInt();
        ui->sumLabel->setText(QString::number(withDrawSum));
        ui->frame->show();
    }
    else{
        ui->sumLabel->setText("Incorrect amount!");
    }
}

