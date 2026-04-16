#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "menuwindow.h"
#include "mainwindow.h"
#include <QEvent>
#include <QDebug>

LoginWindow::LoginWindow(QWidget *parent): QWidget(parent), ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    // Create the ApiClient object for this window
    apiClient = new ApiClient(this);

    //style
    this->setStyleSheet(R"(
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #94a3b8;
        font-size: 13px;
    }
    QLabel#label {
        color: #f1f5f9;
        font-size: 32px;
        font-weight: 500;
    }
    QLabel#labelMessage {
        color: #ef4444;
        font-size: 13px;
    }
    QLineEdit {
        background-color: #1e293b;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 12px;
        font-size: 14px;
    }
    QLineEdit:focus {
        border-color: #3b82f6;
    }
    QPushButton#btnSubmitLogin {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
    QPushButton#btnSubmitLogin:hover {
        background-color: #2563eb;
    }
    QPushButton#btnBackLoginWindow {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 8px 16px;
        font-size: 13px;
    }
    QPushButton#btnBackLoginWindow:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
)");

    // RFID Reader Setup
    m_rfidReader = new RfidReader(this);

    connect(m_rfidReader, &RfidReader::tagScanned, this, [this](const QString &tagId)
    {
        qDebug() << "Scanned RFID tag:" << tagId;
        ui->inputCardNumber->setText(tagId);
    });

    // Open the COM port (Change "COM3" to the correct port if necessary)
    bool isOpen = m_rfidReader->open("COM3") || m_rfidReader->open("COM5");
    if(isOpen) {
        qDebug() << "RFID reader successfully opened on COM3";
    } else {
        qDebug() << "Failed to open RFID reader on COM3";
    }

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(10000);
    connect(pQtimer, &QTimer::timeout, this, &LoginWindow::handleTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(ui->inputCardNumber, &QLineEdit::textChanged, this, &LoginWindow::resetTimer);
    connect(ui->inputPin, &QLineEdit::textChanged, this, &LoginWindow::resetTimer);
    connect(ui->btnSubmitLogin, &QPushButton::clicked, this, &LoginWindow::resetTimer);
    connect(ui->btnBackLoginWindow, &QPushButton::clicked, this, &LoginWindow::resetTimer);

    // back button
    connect(ui->btnBackLoginWindow, &QPushButton::clicked, this, [this]()
    {

        pQtimer->stop();

        MainWindow *mainWin = new MainWindow();
        mainWin->show();
        this->deleteLater();
    });

    // Connect button click to our slot
    connect(ui->btnSubmitLogin, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);

    // Connect API responses
    connect(apiClient, &ApiClient::loginSuccess, this, [this](const QString &token)
    {
        pQtimer->stop();
        ui->labelMessage->setText("Login successful!");

        QString id_card = ui->inputCardNumber->text();
        
        // Pass the token to the menuwindow so it knows who is logged in
        menuwindow *menuWin = new menuwindow(token);
        menuWin->show();

        menuWin->loadAccountInfo(id_card);

        this->deleteLater();
    });

    connect(apiClient, &ApiClient::loginFailed, this, [this](const QString &msg)
    {
        QString displayMsg = msg;

        if (msg == "Card number is not in the database")
        {
            displayMsg = "Card number and pin do not match";
        }

        ui->labelMessage->setText("Failed: " + displayMsg);
    });
}

void LoginWindow::onLoginClicked()
{
    QString cardNumber = ui->inputCardNumber->text();
    QString pin = ui->inputPin->text();

    if (cardNumber.isEmpty() || pin.isEmpty())
    {
        ui->labelMessage->setText("Please enter card number and PIN");
        return;
    }

    ui->labelMessage->setText("Logging in...");
    apiClient->login(cardNumber, pin);

}

void LoginWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
        pQtimer->start();
}

void LoginWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->deleteLater();
}

bool LoginWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}

LoginWindow::~LoginWindow()
{
    delete ui;
}