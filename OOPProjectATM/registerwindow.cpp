#include "registerwindow.h"
#include "ui_registerwindow.h"
#include "mainwindow.h"
#include "createnewcardwindow.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QDebug>
#include <QEvent>

registerWindow::registerWindow(QWidget *parent): QWidget(parent), ui(new Ui::registerWindow)
{
    ui->setupUi(this);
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
        font-size: 36px;
        font-weight: 500;
    }
    QLabel#labelMessage, QLabel#registerWindowLabel {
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
    QPushButton#btnSubmitRegister {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
    QPushButton#btnSubmitRegister:hover {
        background-color: #2563eb;
    }
    QPushButton#btnBackRegisterWindow {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 8px 16px;
        font-size: 13px;
    }
    QPushButton#btnBackRegisterWindow:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
)");

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &registerWindow::handleTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(ui->inputFirstName, &QLineEdit::textChanged, this, &registerWindow::resetTimer);
    connect(ui->inputLastName, &QLineEdit::textChanged, this, &registerWindow::resetTimer);
    connect(ui->inputEmail, &QLineEdit::textChanged, this, &registerWindow::resetTimer);
    connect(ui->inputAddress, &QLineEdit::textChanged, this, &registerWindow::resetTimer);
    connect(ui->inputPhoneNumber, &QLineEdit::textChanged, this, &registerWindow::resetTimer);
    connect(ui->inputPassword, &QLineEdit::textChanged, this, &registerWindow::resetTimer);


    connect(ui->btnSubmitRegister, &QPushButton::clicked, this, &registerWindow::onSubmitRegisterClicked);

    connect(ui->btnBackRegisterWindow, &QPushButton::clicked, this, [this]()
    {
        pQtimer->stop();
        MainWindow *mainWin = new MainWindow();
        mainWin->show();
        this->deleteLater();
    });

    // Connect API responses
    connect(apiClient, &ApiClient::registerSuccess, this, [this](const QJsonObject &responseData)
    {
        QJsonDocument doc(responseData);
        QString jsonString = doc.toJson(QJsonDocument::Indented);
        qDebug() << "Successfully created new record! Backend returned:" << jsonString;

        // Fetch the user_id from the backend response
        int newUserId = responseData.value("user_id").toInt();
        qDebug() << "The new User ID is:" << newUserId;

        ui->registerWindowLabel->setText("Registration successful!");
        
        createNewCardWindow *createNewCardWin = new createNewCardWindow(newUserId, true);
        createNewCardWin->show();
        this->hide();
    });

    connect(apiClient, &ApiClient::registerFailed, this, [this](const QString &msg)
    {
        ui->registerWindowLabel->setText("Registration failed: " + msg);
    });
}

void registerWindow::onSubmitRegisterClicked()
{
    pQtimer->stop();
    QString firstName = ui->inputFirstName->text();
    QString lastName = ui->inputLastName->text();
    QString email = ui->inputEmail->text();
    QString address = ui->inputAddress->text();
    QString phoneNumber = ui->inputPhoneNumber->text();
    QString password = ui->inputPassword->text();

    if (firstName.isEmpty() || lastName.isEmpty() || email.isEmpty() || address.isEmpty() || phoneNumber.isEmpty() || password.isEmpty())
    {
        ui->registerWindowLabel->setText("Please enter all required fields");
        return;
    }

    ui->registerWindowLabel->setText("Registering in...");
    apiClient->registerUser(firstName, lastName, email, address, phoneNumber, password);
}

void registerWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void registerWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->deleteLater();
}

bool registerWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}

registerWindow::~registerWindow()
{
    delete ui;
}
