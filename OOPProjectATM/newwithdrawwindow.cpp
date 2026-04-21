#include "newwithdrawwindow.h"
#include "ui_newwithdrawwindow.h"
#include "newoperationwindow.h"
#include "newoperationwindow.h"
#include "loginwindow.h"
#include "operationconfirmationwindow.h"
#include "mainwindow.h"
#include <QDebug>


newWithdrawWindow::newWithdrawWindow(QString &token, int &idAccount, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newWithdrawWindow)
    , m_token(token)
    , m_idAccount(idAccount)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
        background: transparent;
        font-size: 13px;
    }
    QLabel#label {
        color: #64748b;
        font-size: 11px;
        letter-spacing: 1px;
    }
    QLabel#label_2 {
        color: #f1f5f9;
        font-size: 22px;
        font-weight: 500;
    }
    QLabel#sumLabel {
        color: #3b82f6;
        font-size: 32px;
        font-weight: 500;
    }
    QPushButton#twentyButton, QPushButton#fortyButton,
    QPushButton#fiftyButton, QPushButton#hundredButton,
    QPushButton#anotherButton {
        background-color: #1e293b;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 10px;
        font-size: 15px;
        font-weight: 500;
    }
    QPushButton#twentyButton:hover, QPushButton#fortyButton:hover,
    QPushButton#fiftyButton:hover, QPushButton#hundredButton:hover,
    QPushButton#anotherButton:hover {
        border-color: #3b82f6;
    }
    QPushButton#clearButton {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 10px;
        font-size: 14px;
    }
    QPushButton#clearButton:hover{
        border-color: #94a3b8;
        color: #f1f5f9;
    }
    QPushButton#continueButton {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 10px 24px;
        font-size: 13px;
    }
    QPushButton#continueButton:hover {
        background-color: #2563eb;
    }
    QPushButton#continueButton:disabled {
        background-color: #334155;
        color: #94a3b8;
    }
    QPushButton#cancelButton {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px 20px;
        font-size: 13px;
    }
    QPushButton#cancelButton:hover, QPushButton#cancelpinButton:hover, QPushButton#cancelOtrBtn:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
    QFrame#frame {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 10px;
    }
    QFrame#frame_2 {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 10px;
    }
    QLineEdit#pinEdit, QLineEdit#sumEdit {
        background-color: #0f172a;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
        font-size: 14px;
    }
    QLineEdit#pinEdit:focus, QLineEdit#sumEdit:focus {
        border-color: #3b82f6;
    }
    QPushButton#confirmpinButton, QPushButton#confirmSumButton {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 10px;
        font-size: 13px;
    }
    QPushButton#confirmpinButton:hover, QPushButton#confirmSumButton:hover {
        background-color: #2563eb;
    }
    QPushButton#confirmpinButton:disabled, QPushButton#confirmSumButton:disabled {
        background-color: #334155;
        color: #94a3b8;
    }
    QPushButton#cancelpinButton, QPushButton#cancelOtrBtn {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
        font-size: 13px;
    }
)");
    ui->frame->hide();
    ui->frame_2->hide();
    ui->continueButton->setEnabled(false);
    ui->sumLabel->setText(QString::number(0));
    apiClient = new ApiClient(this);

    apiClient->setToken(m_token);

    // 1. Split the JWT token into its 3 parts: Header, Payload, Signature
    QStringList tokenParts = m_token.split('.');

    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &newWithdrawWindow::handleTimer);

    connect(ui->continueButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->confirmSumButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->cancelOtrBtn, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->cancelpinButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->confirmpinButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->twentyButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->fortyButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->fiftyButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->hundredButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->anotherButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->clearButton, &QPushButton::clicked, this, &newWithdrawWindow::resetTimer);
    connect(ui->sumEdit, &QLineEdit::textChanged, this, &newWithdrawWindow::resetTimer);
    connect(ui->pinEdit, &QLineEdit::textChanged, this, &newWithdrawWindow::resetTimer);


    this->installEventFilter(this);
    resetTimer();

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


    connect(apiClient, &ApiClient::loginSuccess, this, [this](const QString result)
    {

        if(!result.isEmpty())
        {
            qDebug() << "login succesfull";
            apiClient->setToken(m_token);
            //int testi = m_idAccount.toInt();
            apiClient->withdrawTransaction(m_idAccount, withDrawSum);
        }
    });

    connect(apiClient, &ApiClient::loginFailed, this, [this](const QString errorMsg)
    {
        qDebug() << "login failed: " << errorMsg;
        ui->errorLabel->setText(errorMsg);
        
        if (errorMsg.contains("locked", Qt::CaseInsensitive))
        {
            pQtimer->stop();
            MainWindow *mainWin = new MainWindow();
            mainWin->show();
            this->deleteLater();
        }
        else
        {
            ui->pinEdit->clear();
        }
    });

    connect(apiClient, &ApiClient::withdrawSuccesful, this, [this](const QString result)
    {
        qDebug() << "withdraw succesfull";
        pQtimer->stop();
        operationConfirmationWindow *confirmWin = new operationConfirmationWindow(m_token, "Withdrawal", QString::number(withDrawSum));
        confirmWin->show();
        this->deleteLater();
    });

    connect(apiClient, &ApiClient::withdrawFailed, this, [this](const QString errorMsg)
    {
        qDebug() << "withdraw failed";
        ui->errorLabel->setText("Withdraw failed");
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
    ui->continueButton->setEnabled(true);
    withDrawSum = 20;
    ui->sumLabel->setText(QString::number(withDrawSum));

}


void newWithdrawWindow::on_fortyButton_clicked()
{
    ui->frame_2->hide();
    ui->continueButton->setEnabled(true);
    withDrawSum = 40;
    ui->sumLabel->setText(QString::number(withDrawSum));
}


void newWithdrawWindow::on_fiftyButton_clicked()
{
    ui->frame_2->hide();
    ui->continueButton->setEnabled(true);
    withDrawSum = 50;
    ui->sumLabel->setText(QString::number(withDrawSum));
}


void newWithdrawWindow::on_hundredButton_clicked()
{
    ui->frame_2->hide();
    ui->continueButton->setEnabled(true);
    withDrawSum = 100;
    ui->sumLabel->setText(QString::number(withDrawSum));
}


void newWithdrawWindow::on_anotherButton_clicked()
{
    ui->frame_2->show();
    state = 2;
}


void newWithdrawWindow::on_cancelButton_clicked()
{
    pQtimer->stop();
    newOperationWindow *operWin = new newOperationWindow(m_token);
    operWin->show();
    this->close();
}


void newWithdrawWindow::on_continueButton_clicked()
{
    if(state == 1)
    {
        pQtimer->stop();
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
}

void newWithdrawWindow::on_clearButton_clicked()
{
    state = 1;
    withDrawSum = 0;
    ui->frame->hide();
    ui->sumLabel->setText(QString::number(withDrawSum));
    ui->sumEdit->setText(QString::number(withDrawSum));
    ui->continueButton->setEnabled(false);
}


void newWithdrawWindow::on_confirmSumButton_clicked()
{
    withDrawSum = ui->sumEdit->text().toInt();
    state = 1;
    if(withDrawSum % 10 == 0)
    {
        ui->frame_2->hide();
        ui->sumLabel->setText(QString::number(withDrawSum));
        //ui->frame->show();
        ui->continueButton->setEnabled(true);
    }
    else
    {
        ui->errorLabel2->setText("Incorrect amount!");
        ui->sumEdit->clear();
    }
}


void newWithdrawWindow::on_confirmpinButton_clicked()
{
    pQtimer->stop();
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
    state = 1;

}

void newWithdrawWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void newWithdrawWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->deleteLater();
}

bool newWithdrawWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}


