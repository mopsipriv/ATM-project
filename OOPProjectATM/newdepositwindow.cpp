#include "newdepositwindow.h"
#include "ui_newdepositwindow.h"
#include "newoperationwindow.h"
#include <QMessageBox>
#include "operationconfirmationwindow.h"
#include <QEvent>
#include "mainwindow.h"

newDepositWindow::newDepositWindow(const QString &token,int accountId,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newDepositWindow)
{
    ui->setupUi(this);
    this->m_token= token;
    this->id_account=accountId;
    apiClient = new ApiClient(this);

    apiClient->setToken(m_token);

    //Style
    this->setStyleSheet(R"(
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
        font-size: 36px;
        font-weight: 500;
    }
    QLabel#label_2{
        color: #f1f5f9;
        font-size: 28px;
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
    QLineEdit#inputDepositAmount{
        background-color: #0f172a;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
        font-size: 20px;
        font-weight: bold;
    }
    QLineEdit#inputDepositAmount:focus{
        border-color: #3b82f6;
    }

    QPushButton#btnConfirmDeposit {
        background-color: #1e293b;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 10px;
        font-size: 18px;
        font-weight: 500;
    }
    QPushButton#btnConfirmDeposit:hover {
        background-color: #273548;
        border-color: #3b82f6;
    }
)");


    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &newDepositWindow::handleTimer);

        connect(ui->btnConfirmDeposit, &QPushButton::clicked, this, &newDepositWindow::resetTimer);
        connect(ui->inputDepositAmount, &QLineEdit::textChanged, this, &newDepositWindow::resetTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(apiClient, &ApiClient::depositSuccess,this,[this](const QString &message){
        pQtimer->stop();
        operationConfirmationWindow *confirmWin = new operationConfirmationWindow(m_token, "Deposit", m_amount);
        confirmWin->show();
        this->deleteLater();
    });
    connect(apiClient, &ApiClient::depositFailed, this, [this](const QString &message){
        QMessageBox::warning(this, "Failed", message);
    });
}

newDepositWindow::~newDepositWindow()
{
    delete ui;
}

/*
void newDepositWindow::setAccType(QString type) {
    accType = type;
}*/

void newDepositWindow::on_backButton_clicked()
{
    pQtimer->stop();
    newOperationWindow *operationWin= new newOperationWindow(m_token);
    operationWin->show();
    this->hide();
}


void newDepositWindow::on_btnConfirmDeposit_clicked()
{
    pQtimer->stop();

    QString amount=ui->inputDepositAmount->text();
    if(amount.isEmpty()){
        QMessageBox::warning(this,"Empty","Please enter amount");
        return;
    }
    m_amount = amount;
    apiClient->deposit(id_account,amount);
}

void newDepositWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void newDepositWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->deleteLater();
}

bool newDepositWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}


