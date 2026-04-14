#include "menuwindow.h"
#include "ui_menuwindow.h"
#include "profilewindow.h"
#include <QMessageBox>
#include "transactionshistorywindow.h"
#include "newoperationwindow.h"
#include "customerservicewindow.h"
#include "cardsinformationwindow.h"


menuwindow::menuwindow(const QString &token, QWidget *parent) : QDialog(parent), ui(new Ui::menuwindow), m_token(token)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    // Kytketään signaalit slotteihin
    connect(apiClient, &ApiClient::accountInfoReceived, this, &menuwindow::handleAccountInfoReceived);
    connect(apiClient, &ApiClient::accountInfoFailed, this, &menuwindow::handleAccountInfoFailed);

    connect(ui->profileButton, &QPushButton::clicked, this, &menuwindow::onProfileButtonClicked);
   // connect(ui->operationButton, &QPushButton::clicked, this, &menuwindow::on_operationButton_clicked);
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
            ui->debitbalancelabel->setText("Debit: " + balance + " $");
            ui->debitcardlabel->setText("Card: " + cardNumber);
            m_id_account = id_account; // tallennetaan myöhempää käyttöä varten
        }
        else if (type.toLower() == "credit")
        {
            ui->creditlimitlabel->setText("Credit limit: " + creditLimit + " $");
            ui->creditbalancelabel->setText("Credit: " + balance + " $");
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

void menuwindow::on_balanceButton_clicked()
{
    cardsInformationWindow *balanceWin = new cardsInformationWindow(m_token, m_cardNumber);
    balanceWin->show();
    this->hide();
}

void menuwindow::on_historyButton_clicked()
{
    transactionsHistoryWindow *historyWin = new transactionsHistoryWindow(m_token, m_id_account, m_credit_id_account);
    historyWin->show();
    this->hide();
}

void menuwindow::on_customerButton_clicked()
{
    customerServiceWindow *helpWin = new customerServiceWindow(m_token);
    helpWin->show();
    this->hide();
}

void menuwindow::onProfileButtonClicked()
{
    profileWindow *profileWin = new profileWindow(m_token);
    profileWin->show();
    this->hide();
}

void menuwindow::on_operationButton_clicked()
{
    newOperationWindow *operationWin = new newOperationWindow(m_token);
    operationWin->show();
    this->close();
}

void menuwindow::on_exitButton_clicked()
{
    this->close();
}