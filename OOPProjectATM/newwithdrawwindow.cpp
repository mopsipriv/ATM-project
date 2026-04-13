#include "newwithdrawwindow.h"
#include "ui_newwithdrawwindow.h"
#include "newoperationwindow.h"
#include "newoperationwindow.h"
#include "loginwindow.h"
#include "operationconfirmationwindow.h"


newWithdrawWindow::newWithdrawWindow(QString &token, int &idAccount, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newWithdrawWindow)
    , m_token(token)
    , m_idAccount(idAccount)
{
    ui->setupUi(this);
    ui->frame->hide();
    ui->frame_2->hide();
    ui->sumLabel->setText(QString::number(0));
    apiClient = new ApiClient(this);

    apiClient->setToken(m_token);

    // 1. Split the JWT token into its 3 parts: Header, Payload, Signature
    QStringList tokenParts = m_token.split('.');

    if (tokenParts.length() >= 2)
    {
        // 2. Base64 decode the payload (the second part)
        QByteArray payloadBase64 = tokenParts[1].toUtf8();
        // Base64UrlEncoding is needed because JWT uses URL-safe base64 without padding
        QByteArray decodedPayload = QByteArray::fromBase64(payloadBase64, QByteArray::Base64UrlEncoding);

        // 3. Convert JSON into QJsonObject and extract id_user
        QJsonDocument jsonDoc = QJsonDocument::fromJson(decodedPayload);
        QJsonObject jsonObj = jsonDoc.object();

        qDebug() << "TOKENIN PAYLOAD:" << jsonDoc.toJson(QJsonDocument::Compact);

        cardNumber = jsonObj["card_number"].toString();
        //idAccount = jsonObj["id_card"].toInt();
        //qDebug() <<"debug" << idAccount;

    }


    connect(apiClient, &ApiClient::loginSuccess, this, [this](const QString result){

        if(!result.isEmpty()){
            qDebug() << "login succesfull";
            apiClient->setToken(m_token);
            //int testi = m_idAccount.toInt();
            apiClient->withdrawTransaction(m_idAccount, withDrawSum);
            //QNetworkReply *reply;

           // if(reply->error() == QNetworkReply::NoError(){

        }

        else{
            qDebug() << "login failed";
            ui->sumLabel->setText("WRONG PIN!");
        }
    });

    connect(apiClient, &ApiClient::withdrawSuccesful, this, [this](const QString result){


            qDebug() << "withdraw succesfull";

            // if(reply->error() == QNetworkReply::NoError(){
            operationConfirmationWindow *confirmWin = new operationConfirmationWindow(m_token, "Withdrawal", QString::number(withDrawSum));
            confirmWin->show();
            this->hide();

    });

    connect(apiClient, &ApiClient::withdrawFailed, this, [this](const QString errorMsg){
        qDebug() << "withdraw failed";
        ui->sumLabel->setText("Withdraw failed");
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
    ui->sumEdit->setEnabled(false);
    ui->clearButton->setEnabled(false);
    ui->anotherButton->setEnabled(false);
    ui->twentyButton->setEnabled(false);
    ui->fortyButton->setEnabled(false);
    ui->fiftyButton->setEnabled(false);
    ui->hundredButton->setEnabled(false);
    ui->cancelOtrBtn->setEnabled(false);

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

    QString pin = ui->pinEdit->text();
    apiClient->login(cardNumber, pin);
    qDebug() << "Cardnumber: " << cardNumber << " pin: " << pin;


}


void newWithdrawWindow::on_cancelpinButton_clicked()
{
    ui->pinEdit->clear();
    ui->frame->hide();
    ui->sumEdit->setEnabled(true);
    ui->clearButton->setEnabled(true);
    ui->anotherButton->setEnabled(true);
    ui->twentyButton->setEnabled(true);
    ui->fortyButton->setEnabled(true);
    ui->fiftyButton->setEnabled(true);
    ui->hundredButton->setEnabled(true);
    ui->cancelOtrBtn->setEnabled(true);


}


void newWithdrawWindow::on_cancelOtrBtn_clicked()
{
    ui->frame_2->hide();
    withDrawSum = 0;
    ui->sumLabel->setText(QString::number(withDrawSum));

}

