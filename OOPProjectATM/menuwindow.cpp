#include "menuwindow.h"
#include "ui_menuwindow.h"
#include "profilewindow.h"
#include <QMessageBox>
#include "transactionshistorywindow.h"
#include "newoperationwindow.h"
#include "customerservicewindow.h"
#include "cardsinformationwindow.h"
#include "mainwindow.h"
#include <QEvent>
#include <QTimer>
#include <QDateTime>



menuwindow::menuwindow(const QString &token, QWidget *parent) : QDialog(parent), ui(new Ui::menuwindow), m_token(token)
{

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);
    ui->setupUi(this);

    ui->debitbalancelabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->debitcardlabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->debitlabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    ui->balanceFrame->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    ui->line_5->setLineWidth(1);
    ui->line_5->setFixedHeight(1);
    ui->line_5->setAttribute(Qt::WA_TransparentForMouseEvents);

    ui->creditbalancelabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->creditcardlabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->creditlabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    ui->creditlimitlabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    this->setStyleSheet(R"(
    QDialog {
        background-color: #0f172a;
    }
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
        background: transparent;
        font-size: 13px;
    }
    QPushButton#historyButton,
    QPushButton#operationButton,
    QPushButton#balanceButton,
    QPushButton#customerButton,
    QPushButton#profileButton {
        background-color: transparent;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 12px;
        font-size: 14px;
        font-weight: 500;
    }
    QPushButton#historyButton:hover,
    QPushButton#operationButton:hover,
    QPushButton#balanceButton:hover,
    QPushButton#customerButton:hover,
    QPushButton#profileButton:hover {
        background-color: #1e293b;
        border-color: #94a3b8;
    }
    QPushButton#operationButton {
        background-color: #3b82f6;
        border: none;
    }
    QPushButton#operationButton:hover {
        background-color: #2563eb;
        border: none;
    }
    QPushButton#exitButton {
        background-color: transparent;
        color: #ef4444;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
        font-size: 13px;
    }
    QPushButton#exitButton:hover {
        border-color: #ef4444;
    }
    QFrame[frameShape="4"], QFrame[frameShape="5"] {
        color: #1e293b;
        background-color: #1e293b;
    }
    QPushButton#balanceButton {
        background-color: #1e293b;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 12px;
        font-size: 13px;
        text-align: left;
    }
    QPushButton#balanceButton:hover {
        background-color: #273548;
        border-color: #94a3b8;
    }
    QFrame#balanceFrame {
    background: transparent;
    border: none;
    }
    QFrame#line_5 {
    color: #334155;
    background-color: #334155;
    border: none;
    min-height: 1px;
    max-height: 1px;
    height: 1px;
    }

)");

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &menuwindow::handleTimer);

    clockTimer = new QTimer(this);
    connect(clockTimer, &QTimer::timeout, this, &menuwindow::updateDateTime);
    clockTimer->start(1000);
    updateDateTime();

    this->installEventFilter(this);
    resetTimer();

    connect(ui->historyButton, &QPushButton::clicked, this, &menuwindow::resetTimer);
    connect(ui->customerButton, &QPushButton::clicked, this, &menuwindow::resetTimer);
    connect(ui->profileButton, &QPushButton::clicked, this, &menuwindow::resetTimer);
    connect(ui->operationButton, &QPushButton::clicked, this, &menuwindow::resetTimer);
    connect(ui->balanceButton, &QPushButton::clicked, this, &menuwindow::resetTimer);
    connect(ui->exitButton, &QPushButton::clicked, this, &menuwindow::resetTimer);

    // Kytketään signaalit slotteihin
    connect(apiClient, &ApiClient::accountInfoReceived, this, &menuwindow::handleAccountInfoReceived);
    connect(apiClient, &ApiClient::accountInfoFailed, this, &menuwindow::handleAccountInfoFailed);

    connect(apiClient, &ApiClient::userInfoReceived, this, &menuwindow::handleUserInfoReceived);
    
    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);
    QString id_user = QString::number(payloadObj["id_user"].toInt());
    apiClient->getUserInfo(id_user);

    connect(ui->profileButton, &QPushButton::clicked, this, &menuwindow::onProfileButtonClicked);
}

menuwindow::~menuwindow()
{
    delete ui;
}

void menuwindow::loadAccountInfo(const QString &id_card)
{
    apiClient->getAccountInfo(id_card);
}

void menuwindow::handleAccountInfoReceived(const QJsonArray &info)
{
    // Purkataan kortin numero JWT-tokenista
    QString cardNumber = "";
    QStringList tokenParts = m_token.split('.');
    if(tokenParts.size() >= 2)
    {
        QByteArray payloadBase64 = tokenParts[1].toUtf8();
        QByteArray decodedPayload = QByteArray::fromBase64(payloadBase64, QByteArray::Base64UrlEncoding);
        QJsonObject payloadJson = QJsonDocument::fromJson(decodedPayload).object();
        cardNumber = payloadJson["card_number"].toString();
        m_cardNumber = cardNumber;
    }

    // Nollataan labelit ensin
    ui->debitbalancelabel->setText("Debit: -");
    ui->creditbalancelabel->setText("Credit: -");
    ui->creditlimitlabel->setText("Credit limit: -");
    ui->debitcardlabel->setText("");
    ui->creditcardlabel->setText("");

    for (const QJsonValue &val : info)
    {
        QJsonObject account = val.toObject();

        QString type        = account["account_type"].toString();
        // Convert balance to string appropriately whether it was sent as string or number
        QString balance     = account["balance"].isDouble() ? QString::number(account["balance"].toDouble(), 'f', 2) : account["balance"].toString();
        QString creditLimit = account["credit_limit"].isDouble() ? QString::number(account["credit_limit"].toDouble(), 'f', 2) : account["credit_limit"].toString();
        int     id_account  = account["id_account"].toInt();
        int     id_card     = account["id_card"].toInt();

        // Convert type cleanly to lowercase to compare
        if (type.toLower() == "debit")
        {
            ui->debitbalancelabel->setText("Debit: " + balance + " €");
            ui->debitcardlabel->setText("Card: " + cardNumber);
            m_id_account = id_account; // tallennetaan myöhempää käyttöä varten
        }
        else if (type.toLower() == "credit")
        {
            ui->creditlimitlabel->setText("Credit limit: " + creditLimit + " €");
            ui->creditbalancelabel->setText("Credit: " + balance + " €");
            ui->creditcardlabel->setText("Card: " + cardNumber);
            m_credit_id_account = id_account;
        }
    }
}

void menuwindow::handleAccountInfoFailed(const QString &error)
{
    QMessageBox::critical(this, "Virhe", "Tilin tietojen haku epäonnistui:\n" + error);
    qDebug() << "accountInfoFailed! Error:" << error;
}

void menuwindow::handleUserInfoReceived(const QJsonObject &user)
{
    if (!user.isEmpty())
    {
        QString firstName = user["fname"].toString();
        ui->welcomelabel->setText("Welcome, " + firstName + "!");
    }
}

void menuwindow::on_balanceButton_clicked()
{
    pQtimer->stop();
    cardsInformationWindow *balanceWin = new cardsInformationWindow(m_token, m_cardNumber);
    balanceWin->show();
    this->deleteLater();
}

void menuwindow::on_historyButton_clicked()
{
    pQtimer->stop();
    transactionsHistoryWindow *historyWin = new transactionsHistoryWindow(m_token, m_id_account, m_credit_id_account);
    historyWin->show();
    this->deleteLater();
}

void menuwindow::on_customerButton_clicked()
{
    pQtimer->stop();
    customerServiceWindow *helpWin = new customerServiceWindow(m_token);
    helpWin->show();
    this->deleteLater();
}

void menuwindow::onProfileButtonClicked()
{
    pQtimer->stop();
    profileWindow *profileWin = new profileWindow(m_token);
    profileWin->show();
    this->deleteLater();
}

void menuwindow::on_operationButton_clicked()
{
    pQtimer->stop();
    newOperationWindow *operationWin = new newOperationWindow(m_token);
    operationWin->show();
    this->deleteLater();
}

void menuwindow::on_exitButton_clicked()
{
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->deleteLater();
}

void menuwindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void menuwindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->close();
}

bool menuwindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}

void menuwindow::updateDateTime() {
    QDateTime now = QDateTime::currentDateTime();
    QString text = now.toString("dd.MM.yyyy  hh:mm:ss");
    ui->label_datetime->setText(text);
}