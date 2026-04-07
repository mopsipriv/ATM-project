#include "menuwindow.h"
#include "ui_menuwindow.h"
#include <QMessageBox>

menuwindow::menuwindow(const QString &token, QWidget *parent) : 
    QDialog(parent), 
    ui(new Ui::menuwindow), 
    m_token(token)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    connect(apiClient, &ApiClient::accountInfoReceived, this, &menuwindow::on_accountInfo_received);

    connect(apiClient, &ApiClient::accountInfoFailed, this, &menuwindow::on_accountInfo_failed);
    
}


void menuwindow::loadAccountInfo(const QString &id_card)
{
    apiClient->getAccountInfo(id_card);   // ✅ request account info now
}

menuwindow::~menuwindow()
{
    delete ui;
}

void menuwindow::on_historyButton_clicked()
{

    QMessageBox::information(this, "History", "History for account ID: " + QString::number(m_id_account));
}


void menuwindow::on_customerButton_clicked()
{

}


void menuwindow::on_profileButton_clicked()
{

}


void menuwindow::on_operationButton_clicked()
{

}


void menuwindow::on_balanceButton_clicked()
{

}


void menuwindow::on_exitButton_clicked()
{

}


void menuwindow::on_accountInfo_received(const QJsonArray &info)
{
    if (info.isEmpty())
        return;

    QJsonObject obj = info[0].toObject();

    m_id_account = obj["id_account"].toInt();

    if (obj.contains("debit"))
        ui->debitbalancelabel->setText(QString::number(obj["debit"].toDouble()) + " €");

    if (obj.contains("credit"))
        ui->creditbalancelabel->setText(QString::number(obj["credit"].toDouble()) + " €");

    if (obj.contains("balance"))
        ui->balancelabel->setText("BALANCE: " + QString::number(obj["balance"].toDouble()) + " €");
}


void menuwindow::on_accountInfo_failed(const QString &error)
{
    QMessageBox::warning(this, "Account Info Error", error);
}