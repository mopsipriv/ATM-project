#include "createnewcardwindow.h"
#include "ui_createnewcardwindow.h"
#include "loginwindow.h"
#include "mainwindow.h"
#include "cardsinformationwindow.h"
#include <QEvent>
#include <QDebug>
#include <QJsonObject>

createNewCardWindow::createNewCardWindow(int userId, bool isFromRegister, const QString &token, QWidget *parent) : QWidget(parent), ui(new Ui::createNewCardWindow), m_userId(userId), m_isFromRegister(isFromRegister), m_token(token)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    m_rfidReader = new RfidReader(this);

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &createNewCardWindow::handleTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(ui->confirmCardButton, &QPushButton::clicked, this, &createNewCardWindow::resetTimer);
    connect(ui->accountTypeComboBox, &QComboBox::currentTextChanged, this, &createNewCardWindow::resetTimer);
    connect(ui->scanCardEdit, &QLineEdit::textChanged, this, &createNewCardWindow::resetTimer);
    connect(ui->newPinEdit, &QLineEdit::textChanged, this, &createNewCardWindow::resetTimer);
    connect(ui->creditLimitEdit, &QLineEdit::textChanged, this, &createNewCardWindow::resetTimer);

    connect(ui->confirmCardButton, &QPushButton::clicked, this, &createNewCardWindow::on_confirmCButton_clicked);
    connect(ui->createNewCardCancelCardCreationButton, &QPushButton::clicked, this, &createNewCardWindow::cancelCardCreationButtonClicked);

    // Card scanning rfid reader
    connect(m_rfidReader, &RfidReader::tagScanned, this, [this](const QString &tagId)
    {
        qDebug() << "Scanned RFID tag:" << tagId;
        ui->scanCardEdit->setText(tagId);
    });

    // Open the COM port
    bool isOpen = m_rfidReader->open("COM3") || m_rfidReader->open("COM5");

    // what happens when selecting account type from dropdown
    connect(ui->accountTypeComboBox, &QComboBox::currentTextChanged, this, [this](const QString &text)
    {
        pQtimer->stop();
        if(text == "Debit")
        {
            ui->creditLimitEdit->setText("0");
            ui->creditLimitEdit->hide();
            ui->creditLimitLabel->hide();
        }
        else
        {
            ui->creditLimitEdit->show();
            ui->creditLimitLabel->show();
        }
        qDebug() << "Selected:" << text;
    });

    // Trigger the logic immediately for the default value
    emit ui->accountTypeComboBox->currentTextChanged(ui->accountTypeComboBox->currentText());

    connect(apiClient, &ApiClient::cardCreationSuccess, this, [this]()
    {
        pQtimer->stop();
        ui->createNewCardWindowLabel->setText("Card creation successful!");
        qDebug() << "Card creation successful!";
        
        LoginWindow *loginWin = new LoginWindow();
        loginWin->show();
        this->deleteLater();
    });

    connect(apiClient, &ApiClient::cardCreationFailed, this, [this](const QString &msg)
    {
        qDebug() << "Card creation failed: " << msg;
        ui->createNewCardWindowLabel->setText("Card creation failed: " + msg);
    });
}

void createNewCardWindow::on_confirmCButton_clicked()
{
    pQtimer->stop();
    QString newCardNumber = ui->scanCardEdit->text();
    QString selectedAccountType = ui->accountTypeComboBox->currentText();
    QString newPin = ui->newPinEdit->text();
    QString creditLimit = ui->creditLimitEdit->text();
    pQtimer->stop();

    if (newCardNumber.isEmpty() || selectedAccountType.isEmpty() || newPin.isEmpty())
    {
        ui->createNewCardWindowLabel->setText("Please enter all required fields");
        return;
    }

    ui->createNewCardWindowLabel->setText("Registering in...");
    apiClient->createNewCard(newCardNumber, selectedAccountType, newPin, m_userId, creditLimit);
}

void createNewCardWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void createNewCardWindow::handleTimer(){
    pQtimer->stop();
    m_rfidReader->close();

    if (m_isFromRegister) 
    {
        apiClient->deleteUser(QString::number(m_userId));
    }

    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->close();
}

void createNewCardWindow::cancelCardCreationButtonClicked()
{
    pQtimer->stop();
    m_rfidReader->close();
    if(!m_isFromRegister)
    {
        QJsonObject payloadObj;
        apiClient->decodeJwtToken(m_token, payloadObj);
        QString cardNumber = payloadObj["card_number"].toString();
        
        cardsInformationWindow *cardInfoWin = new cardsInformationWindow(m_token, cardNumber);
        cardInfoWin->show();
        this->close();
    }
    else
    {
        MainWindow *mainWin = new MainWindow();
        mainWin->show();
        this->close();
    }

}

bool createNewCardWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}

createNewCardWindow::~createNewCardWindow()
{
    delete ui;
}



