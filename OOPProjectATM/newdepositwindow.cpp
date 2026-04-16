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


