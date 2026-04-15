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

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &registerWindow::handleTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(ui->btnSubmitRegister, &QPushButton::clicked, this, &registerWindow::resetTimer);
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
        this->hide();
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
    this->hide();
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
