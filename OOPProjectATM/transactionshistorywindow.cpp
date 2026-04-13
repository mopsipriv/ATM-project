#include "transactionshistorywindow.h"
#include "ui_transactionshistorywindow.h"
#include <QJsonObject>
#include <QJsonArray>
#include "menuwindow.h"
#include <QDebug>

transactionsHistoryWindow::transactionsHistoryWindow(const QString &token, int accountId, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::transactionsHistoryWindow)
{
    ui->setupUi(this);
    this->m_token = token;
    this->id_account = accountId;
    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);
    currentPage = 1;
    connect(apiClient, &ApiClient::transactionHistorySuccess, this, [this](const QJsonArray &items){
        ui->tableTransactions->setRowCount(0);
        int row = 0;
        for(const QJsonValue &val : items){
            QJsonObject obj = val.toObject();
            ui->tableTransactions->insertRow(row);
            ui->tableTransactions->setItem(row, 0, new QTableWidgetItem(obj["transaction_time"].toString()));
            ui->tableTransactions->setItem(row, 1, new QTableWidgetItem(QString::number(obj["id_transaction"].toInt())));
            ui->tableTransactions->setItem(row, 2, new QTableWidgetItem(obj["operation_type"].toString()));
            ui->tableTransactions->setItem(row, 3, new QTableWidgetItem(QString::number(obj["amount"].toString().toDouble(), 'f',2)));
            row++;
        }
    });
    loadTransactions();
}

transactionsHistoryWindow::~transactionsHistoryWindow()
{
    delete ui;
}


void transactionsHistoryWindow::on_btnBackViewTransactionsHistory_clicked()
{
    if (currentPage > 1) {
        currentPage--;
        loadTransactions();
    }
}


void transactionsHistoryWindow::on_btnNextViewTransactionsHistoryWindow_clicked()
{

    currentPage=currentPage+1;
    loadTransactions();
}


void transactionsHistoryWindow::on_btnBackTransactionsHistoryWindow_clicked()
{
    menuwindow *menuWin = new menuwindow(m_token);

    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);

    if (!payloadObj.isEmpty())
    {
        // Note: Since this is id_card, we convert it to string as expected by loadAccountInfo
        QString id_card_str = QString::number(payloadObj["id_card"].toInt());

        // 4. Load the data using id_card
        menuWin->loadAccountInfo(id_card_str);
    }
    menuWin->show();
    this->hide();
}

void transactionsHistoryWindow::loadTransactions(){
    int offset = (currentPage - 1) * 10;
    apiClient->transactionHistory(id_account, offset);

}
