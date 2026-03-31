#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "menuwindow.h"

LoginWindow::LoginWindow(QWidget *parent): QWidget(parent), ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    // Connect button click to our slot
    connect(ui->btnSubmitLogin, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);

    // Connect API responses
    connect(&ApiClient::instance(), &ApiClient::loginSuccess, this, [this](const QString &token)
    {
        ui->labelMessage->setText("Login successful!");
        
        menuwindow *menuWin = new menuwindow();
        menuWin->show();
        this->hide();
    });

    connect(&ApiClient::instance(), &ApiClient::loginFailed, this, [this](const QString &msg)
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
    ApiClient::instance().login(cardNumber, pin);

}

LoginWindow::~LoginWindow()
{
    delete ui;
}