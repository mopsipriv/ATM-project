#include "newwithdrawwindow.h"
#include "ui_newwithdrawwindow.h"
#include "newoperationwindow.h"
#include "newoperationwindow.h"
#include "loginwindow.h"

newWithdrawWindow::newWithdrawWindow(QString &token, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newWithdrawWindow)
    , m_token(token)
{
    ui->setupUi(this);
    ui->frame->hide();
    ui->frame_2->hide();
    ui->sumLabel->setText(QString::number(0));
    apiClient = new ApiClient(this);

    connect(apiClient, &ApiClient::loginSuccess, this, [this](const QString result){

        if(!result.isEmpty()){
            qDebug() << "login succesfull";
            apiClient->withdrawTransaction(1, withDrawSum);
        }

        else{
            qDebug() << "login failed";
            ui->sumLabel->setText("WRONG PIN!");
        }
    });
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
    newOperationWindow *operWin = new newOperationWindow(m_token);

    operWin->show();
    this->close();
}


void newWithdrawWindow::on_continueButton_clicked()
{
    ui->frame->show();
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
    withDrawSum = ui->sumEdit->text().toInt();

    if(withDrawSum % 10 == 0){

        ui->sumLabel->setText(QString::number(withDrawSum));
        //ui->frame->show();
    }
    else{
        ui->sumLabel->setText("Incorrect amount!");
        ui->sumEdit->clear();
    }
}


void newWithdrawWindow::on_confirmpinButton_clicked()
{
    //QString cNumber = cardNumber;
    QString pin = ui->pinEdit->text();
    //QString cardNumber = pin;
    apiClient->login(m_token, pin);
    qDebug() << "Cardnumber: " << m_token << " pin: " << pin;




}


void newWithdrawWindow::on_cancelpinButton_clicked()
{
    ui->pinEdit->clear();
    ui->frame->hide();

}

