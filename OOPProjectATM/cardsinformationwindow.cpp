#include "cardsinformationwindow.h"
#include "ui_cardsinformationwindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QDebug>

cardsInformationWindow::cardsInformationWindow(const QString &token, const QString &cardId, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::cardsInformationWindow),
      m_token(token),
      m_cardId(cardId)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    connect(apiClient, &ApiClient::accountInfoReceived,
            this, &cardsInformationWindow::handleAccountInfoReceived);

    connect(apiClient, &ApiClient::accountInfoFailed,
            this, &cardsInformationWindow::handleAccountInfoFailed);

    apiClient->getAccountInfo(m_cardId);
}

cardsInformationWindow::~cardsInformationWindow()
{
    delete ui;
}

void cardsInformationWindow::handleAccountInfoReceived(const QJsonArray &info)
{
    // Reset
    ui->accountTypeLabel1->setText("-");
    ui->currencyAmountLabel1->setText("0");

    ui->accountTypeLabel2->setText("-");
    ui->currencyAMountLabel2->setText("0");

    for (const QJsonValue &val : info)
    {
        QJsonObject account = val.toObject();

        QString type = account["account_type"].toString();

        QString balance = account["balance"].isDouble()
            ? QString::number(account["balance"].toDouble(), 'f', 2)
            : account["balance"].toString();

        QString creditLimit = account["credit_limit"].isDouble()
            ? QString::number(account["credit_limit"].toDouble(), 'f', 2)
            : account["credit_limit"].toString();

        if (type.toLower() == "debit")
        {
            ui->accountTypeLabel1->setText("Debit");
            ui->currencyAmountLabel1->setText(balance + " €");
        }
        else if (type.toLower() == "credit")
        {
            ui->accountTypeLabel2->setText("Credit");
            ui->currencyAMountLabel2->setText(creditLimit + " €");
        }
    }
}

void cardsInformationWindow::handleAccountInfoFailed(const QString &error)
{
    qDebug() << "Virhe:" << error;
}
