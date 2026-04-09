#include "createnewcardwindow.h"
#include "ui_createnewcardwindow.h"
#include "loginwindow.h"

createNewCardWindow::createNewCardWindow(int userId, QWidget *parent) : QWidget(parent), ui(new Ui::createNewCardWindow), m_userId(userId)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);

    connect(ui->confirmCardButton, &QPushButton::clicked, this, &createNewCardWindow::on_confirmCButton_clicked);

    // what happens when selecting account type from dropdown
    connect(ui->accountTypeComboBox, &QComboBox::currentTextChanged, this, [this](const QString &text)
    {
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
        ui->createNewCardWindowLabel->setText("Card creation successful!");
        qDebug() << "Card creation successful!";
        
        LoginWindow *loginWin = new LoginWindow();
        loginWin->show();
        this->hide();
    });

    connect(apiClient, &ApiClient::cardCreationFailed, this, [this](const QString &msg)
    {
        qDebug() << "Card creation failed: " << msg;
        ui->createNewCardWindowLabel->setText("Card creation failed: " + msg);
    });
}

createNewCardWindow::~createNewCardWindow()
{
    delete ui;
}

void createNewCardWindow::on_confirmCButton_clicked()
{
    QString newCardNumber = ui->scanCardEdit->text();
    QString selectedAccountType = ui->accountTypeComboBox->currentText();
    QString newPin = ui->newPinEdit->text();
    QString creditLimit = ui->creditLimitEdit->text();

    if (newCardNumber.isEmpty() || selectedAccountType.isEmpty() || newPin.isEmpty())
    {
        ui->createNewCardWindowLabel->setText("Please enter all required fields");
        return;
    }

    ui->createNewCardWindowLabel->setText("Registering in...");
    apiClient->createNewCard(newCardNumber, selectedAccountType, newPin, m_userId, creditLimit);
}

