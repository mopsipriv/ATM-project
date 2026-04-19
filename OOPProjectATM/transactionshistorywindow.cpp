#include "transactionshistorywindow.h"
#include "ui_transactionshistorywindow.h"
#include <QJsonObject>
#include <QJsonArray>
#include "menuwindow.h"
#include "mainwindow.h"
#include <QDebug>
#include <QDateTime>
#include <QEvent>
#include <vector>
#include <algorithm>


transactionsHistoryWindow::transactionsHistoryWindow(const QString &token, int accountId, int creditAccountId, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::transactionsHistoryWindow)
{
    ui->setupUi(this);
    this->m_token = token;
    this->id_account = accountId;
    this->id_credit_account = creditAccountId;
    qDebug() << "transactionsHistoryWindow id_account:" << id_account;
    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);
    currentPage = 1;

    //style
    this->setStyleSheet(R"(
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
        font-size: 36px;
        font-weight: 500;
    }
    QTableWidget {
        background-color: #1e293b;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 8px;
        gridline-color: #334155;
        font-size: 13px;
    }
    QTableWidget::item {
        padding: 8px;
    }
    QTableWidget::item:selected {
        background-color: #3b82f6;
        color: white;
    }
    QHeaderView::section {
        background-color: #1e293b;
        color: #94a3b8;
        border: none;
        border-bottom: 1px solid #334155;
        padding: 8px;
        font-size: 13px;
    }
    QPushButton {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px 24px;
        font-size: 14px;
    }
    QPushButton:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
    QPushButton#btnBackTransactionsHistoryWindow {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 8px 16px;
        font-size: 13px;
    }
    QPushButton#btnBackTransactionsHistoryWindow:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
)");

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &transactionsHistoryWindow::handleTimer);

    connect(ui->btnNextViewTransactionsHistoryWindow, &QPushButton::clicked, this, &transactionsHistoryWindow::resetTimer);
    connect(ui->btnBackViewTransactionsHistory, &QPushButton::clicked, this, &transactionsHistoryWindow::resetTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(apiClient, &ApiClient::transactionHistorySuccess, this, [this](const QJsonArray &items){
        for(const QJsonValue &val : items){
            m_allItems.append(val);
        }
        m_pendingRequests--;

        if(m_pendingRequests == 0){
            std::vector<QJsonObject> sortedItems;
            for(const QJsonValue &val : m_allItems){
                sortedItems.push_back(val.toObject());
            }
            std::sort(sortedItems.begin(), sortedItems.end(), [](const QJsonObject &a, const QJsonObject &b) {
                return QDateTime::fromString(a["transaction_time"].toString(), Qt::ISODate) >
                       QDateTime::fromString(b["transaction_time"].toString(), Qt::ISODate);
            });

            ui->tableTransactions->setRowCount(0);

            int start = (currentPage - 1) * 10;
            int end = start + 10;
            int row = 0;
            for(int i = start; i < end && i < sortedItems.size(); ++i) {
                const QJsonObject &obj = sortedItems[i];
                ui->tableTransactions->insertRow(row);
                QDateTime utcTime = QDateTime::fromString(obj["transaction_time"].toString(), Qt::ISODate);
                utcTime.setTimeSpec(Qt::UTC);
                QString localTime = utcTime.addSecs(6 * 3600).toString("yyyy-MM-dd hh:mm:ss");

                ui->tableTransactions->setItem(row, 0, new QTableWidgetItem(localTime));
                ui->tableTransactions->setItem(row, 1, new QTableWidgetItem(QString::number(obj["id_transaction"].toInt())));
                ui->tableTransactions->setItem(row, 2, new QTableWidgetItem(obj["operation_type"].toString()));
                ui->tableTransactions->setItem(row, 3, new QTableWidgetItem(QString::number(obj["amount"].toString().toDouble(), 'f', 2) + " €"));
                ui->tableTransactions->setItem(row, 4, new QTableWidgetItem(obj["account_type"].toString()));

                row++;
            }
            ui->btnNextViewTransactionsHistoryWindow->setEnabled(end < sortedItems.size());
            ui->btnBackViewTransactionsHistory->setEnabled(currentPage > 1);
            ui->tableTransactions->setEditTriggers(QAbstractItemView::NoEditTriggers);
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
    pQtimer->stop();

    menuwindow *menuWin = new menuwindow(m_token);

    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);

    if (!payloadObj.isEmpty())
    {

        QString id_card_str = QString::number(payloadObj["id_card"].toInt());
        menuWin->loadAccountInfo(id_card_str);
    }
    menuWin->show();
    this->close();
}

void transactionsHistoryWindow::loadTransactions(){
    int offset = (currentPage - 1) * 10;
    m_allItems = QJsonArray();
    m_pendingRequests = 0;

    if (id_account > 0) {
        m_pendingRequests++;
    }
    if (id_credit_account > 0) {
        m_pendingRequests++;
    }

    if (id_account > 0) {
        apiClient->transactionHistory(id_account, offset);
    }
    if (id_credit_account > 0) {
        apiClient->transactionHistory(id_credit_account, offset);
    }
}

void transactionsHistoryWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void transactionsHistoryWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->hide();
}

bool transactionsHistoryWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}


