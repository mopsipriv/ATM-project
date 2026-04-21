#include "cardsinformationwindow.h"
#include "menuwindow.h"
#include "ui_cardsinformationwindow.h"
#include "mainwindow.h"
#include "createnewcardwindow.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QDebug>
#include <QEvent>

cardsInformationWindow::cardsInformationWindow(const QString &token, const QString &cardId, QWidget *parent)
    : QWidget(parent), ui(new Ui::cardsInformationWindow), m_token(token), m_cardId(cardId)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
    Qcardsinformationwindow {
        background-color: #0f172a;
    }
    QWidget {
        background-color: #0f172a;
    }
    QLabel#accountTypeLabel1 {
        color: #94a3b8;
    }
    QLabel#cardIdLabel1 {
        color: #94a3b8;
    }
    QLabel#accountTypeLabel2 {
        color: #94a3b8;
    }
    QLabel#cardIdLabel2 {
        color: #94a3b8;
    }
    QLabel#creditLimitLabel {
        color: #94a3b8;
    }
        QLabel#currencyAmountLabel3 {
        color: #c3ccd4;
    }
    QFrame#line {
        color: #94a3b8;
        background-color: #2d3748;
        border: none;
        max-height: 1px;
    }
    QFrame#frame {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 12px;
        font-size: 14px;
    }
    QFrame#frame_2 {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 12px;
        font-size: 14px;
    }
    QLabel {
        background-color: transparent;
        color: #f1f5f9;
    }
    QPushButton#createNewCardButton {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
    QPushButton#createNewCardButton:hover {
        background-color: #2563eb;
    }

    QPushButton#BackCardsInfoWindowButton {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
    }
    QPushButton#BackCardsInfoWindowButton:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
        background-color: #1e293b;
    }

)");

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &cardsInformationWindow::handleTimer);

    connect(ui->createNewCardButton, &QPushButton::clicked, this, &cardsInformationWindow::onCreateNewCardButtonClicked);


    connect(apiClient, &ApiClient::accountInfoReceived,
            this, &cardsInformationWindow::handleAccountInfoReceived);
    connect(apiClient, &ApiClient::accountInfoFailed,
            this, &cardsInformationWindow::handleAccountInfoFailed);
    connect(ui->BackCardsInfoWindowButton, &QPushButton::clicked,
            this, &cardsInformationWindow::BackCardsInfoWindowButton);

    apiClient->getAccountInfo(m_cardId);
}

cardsInformationWindow::~cardsInformationWindow()
{
    delete ui;
}

void cardsInformationWindow::handleAccountInfoReceived(const QJsonArray &info)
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
    }

    // Nollataan labelit ensin
    ui->accountTypeLabel1->setText("-");
    ui->cardIdLabel1->setText("-");
    ui->currencyAmountLabel1->setText("0");

    ui->accountTypeLabel2->setText("-");
    ui->cardIdLabel2->setText("-");
    ui->currencyAMountLabel2->setText("0");

    ui->creditLimitLabel->setText("-");
    //ui->cardIdLabel3->setText("-");
    ui->currencyAmountLabel3->setText("0");

    for (const QJsonValue &val : info)
    {
        QJsonObject account = val.toObject();

        QString type        = account["account_type"].toString();
        QString balance     = account["balance"].isDouble() ? QString::number(account["balance"].toDouble(), 'f', 2) : account["balance"].toString();
        QString creditLimit = account["credit_limit"].isDouble() ? QString::number(account["credit_limit"].toDouble(), 'f', 2) : account["credit_limit"].toString();

        if (type.toLower() == "debit")
        {
            ui->accountTypeLabel1->setText("Debit");
            ui->cardIdLabel1->setText("Card: " + cardNumber);
            ui->currencyAmountLabel1->setText(balance + " €");
        }
        else if (type.toLower() == "credit")
        {
            ui->accountTypeLabel2->setText("Credit");
            ui->cardIdLabel2->setText("Card: " + cardNumber);
            ui->currencyAMountLabel2->setText(balance + " €");

            ui->creditLimitLabel->setText("Credit limit");
           // ui->cardIdLabel3->setText("Card: " + cardNumber);
            ui->currencyAmountLabel3->setText(creditLimit + " €");
        }
    }
}

void cardsInformationWindow::handleAccountInfoFailed(const QString &error)
{
    qDebug() << "Virhe:" << error;
}

void cardsInformationWindow::BackCardsInfoWindowButton()
{
    pQtimer->stop();
    menuwindow *menuWin= new menuwindow(m_token);

    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);

    if (!payloadObj.isEmpty())
    {
        QString id_card_str = QString::number(payloadObj["id_card"].toInt());
        menuWin->loadAccountInfo(id_card_str);
    }

    menuWin->show();
    this->hide();
}

void cardsInformationWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void cardsInformationWindow::onCreateNewCardButtonClicked()
{
    pQtimer->stop();
    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);
    int userId = payloadObj["id_user"].toInt();

    createNewCardWindow *createNewCardWin = new createNewCardWindow(userId, false, m_token);
    createNewCardWin->show();
    this->close();
}

void cardsInformationWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->hide();
}

bool cardsInformationWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}