#include "newoperationwindow.h"
#include "ui_newoperationwindow.h"
#include "newwithdrawwindow.h"
#include "newdepositwindow.h"
#include "menuwindow.h"
#include "mainwindow.h"
#include <QEvent>



newOperationWindow::newOperationWindow(QString &token,QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newOperationWindow), m_token(token)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
    Qnewoperationwindow {
        background-color: #0f172a;
    }
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
    }
<<<<<<< HEAD
    QPushButton#backBtn1:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
 QPushButton#chooseDebitBtn, QPushButton#chooseCreditBtn, QPushButton#DepositBtn, QPushButton#WithdrawBtn {
=======

QPushButton#WithdrawBtn {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
QPushButton#WithdrawBtn:hover {
        background-color: #2563eb;
    }
QPushButton#DepositBtn {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
QPushButton#DepositBtn:hover {
        background-color: #2563eb;
    }
    QPushButton#backBtn1 {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
    }
    QPushButton#backBtn1:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
        background-color: #1e293b;
    }


QPushButton#chooseCreditBtn {
>>>>>>> 32f3d20a7ef6dfdeeaca0792e8ea80a1c0fce427
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
<<<<<<< HEAD
 QPushButton#chooseDebitBtn:hover, QPushButton#chooseCreditBtn:hover, QPushButton#DepositBtn:hover, QPushButton#WithdrawBtn:hover {
        background-color: #2563eb;
    }

    QPushButton#backBtn:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
    QPushButton#backBtn, QPushButton#backBtn1{
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
=======
QPushButton#chooseCreditBtn:hover {
        background-color: #2563eb;
>>>>>>> 32f3d20a7ef6dfdeeaca0792e8ea80a1c0fce427
    }
QPushButton#chooseDebitBtn {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
QPushButton#chooseDebitBtn:hover {
        background-color: #2563eb;
    }
    QPushButton#backBtn {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
    }
    QPushButton#backBtn:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
        background-color: #1e293b;
    }
)");

    apiClient = new ApiClient(this);

    QStringList tokenParts = m_token.split('.');
    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &newOperationWindow::handleTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(ui->WithdrawBtn, &QPushButton::clicked, this, &newOperationWindow::resetTimer);
    connect(ui->DepositBtn, &QPushButton::clicked, this, &newOperationWindow::resetTimer);
    connect(ui->chooseDebitBtn, &QPushButton::clicked, this, &newOperationWindow::resetTimer);
    connect(ui->chooseCreditBtn, &QPushButton::clicked, this, &newOperationWindow::resetTimer);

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

        id_card = QString::number(jsonObj["id_card"].toInt());
        //idAccount = jsonObj["id_card"].toInt();
        //qDebug() <<"debug" << idAccount;


    }

    apiClient->setToken(m_token);

    connect(apiClient, &ApiClient::accountInfoReceived, this, [this](const QJsonArray result){

        qDebug() << "Tilitiedot vastaanotettu, tilejä:" << result.size();
        this->accountList = result;
        if(result.size() != 2){
            ui->stackedWidget->setCurrentIndex(0);
            this->accId = result[0].toObject()["id_account"].toInt();
            qDebug() << "accId: " << accId;

        }
        else{
            ui->stackedWidget->setCurrentIndex(1);

        }

    });

    qDebug() << id_card;
    apiClient->getAccountInfo(id_card);


}

newOperationWindow::~newOperationWindow()
{
    delete ui;
}

void newOperationWindow::on_chooseDebitBtn_clicked()
{
    pQtimer->stop();
    for (const QJsonValue &value : accountList) {
        QJsonObject obj = value.toObject();

        if (obj["account_type"].toString().toLower() == "debit") {
            accId = obj["id_account"].toInt();
            qDebug() << "Debittili: " << accId;
            break;
        }
    }
    ui->stackedWidget->setCurrentIndex(0); // vaihtaa sivun deposit withdraw ikkunaan
}


void newOperationWindow::on_chooseCreditBtn_clicked()
{
    pQtimer->stop();
    for (const QJsonValue &value : accountList) {
        QJsonObject obj = value.toObject();
        if (obj["account_type"].toString().toLower() == "credit") {
            accId = obj["id_account"].toInt();
            qDebug() << "Credit tili: " << accId;
            break;
        }
    }
    ui->stackedWidget->setCurrentIndex(0); // vaihtaa sivun deposit withdraw ikkunaan
}


void newOperationWindow::on_WithdrawBtn_clicked()
{

    newWithdrawWindow *withdrawWin = new newWithdrawWindow(m_token,accId);
    withdrawWin->show();
    this->deleteLater();

}


void newOperationWindow::on_DepositBtn_clicked()
{

    newDepositWindow *depositWin = new newDepositWindow(m_token,accId);
    depositWin->show();
    this->deleteLater();
}

void newOperationWindow::on_backBtn_clicked()
{
    pQtimer->stop();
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
    this->close();
}


void newOperationWindow::on_backBtn1_clicked()
{
    pQtimer->stop();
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
    this->close();
}

void newOperationWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void newOperationWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->deleteLater();
}

bool newOperationWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}
