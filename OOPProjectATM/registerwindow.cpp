#include "registerwindow.h"
#include "ui_registerwindow.h"
#include "mainwindow.h"
#include "createnewcardwindow.h"

registerWindow::registerWindow(QWidget *parent): QWidget(parent), ui(new Ui::registerWindow)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);

    connect(ui->btnSubmitRegister, &QPushButton::clicked, this, &registerWindow::onSubmitRegisterClicked);

    connect(ui->btnBackRegisterWindow, &QPushButton::clicked, this, [this]()
    {
        MainWindow *mainWin = new MainWindow();
        mainWin->show();
        this->hide();
    });

    // Connect API responses
    connect(apiClient, &ApiClient::registerSuccess, this, [this]()
    {
        ui->registerWindowLabel->setText("Registration successful!");
        
        createNewCardWindow *createNewCardWin = new createNewCardWindow();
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

registerWindow::~registerWindow()
{
    delete ui;
}
