#include "createnewcardwindow.h"
#include "ui_createnewcardwindow.h"

createNewCardWindow::createNewCardWindow(int userId, QWidget *parent) : QWidget(parent), ui(new Ui::createNewCardWindow), m_userId(userId)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);

    connect(ui->confirmCardButton, &QPushButton::clicked, this, &createNewCardWindow::on_confirmCButton_clicked);

    // what happens when selecting account type from dropdown
    connect(ui->accountTypeComboBox, &QComboBox::currentTextChanged, this, [this](const QString &text)
    {
        if(text == "debit")
        {
            ui->creditLimitEdit->hide();
        }
        else
        {
            ui->creditLimitEdit->show();
        }
        qDebug() << "Selected:" << text;
    });

    connect(apiClient, &ApiClient::cardCreationSuccess, this, [this]()
    {
        //ui->registerWindowLabel->setText("Card creation successful!");
        qDebug() << "Card creation successful!";
        
        /*createNewCardWindow *createNewCardWin = new createNewCardWindow();
        createNewCardWin->show();
        this->hide();*/
    });

    connect(apiClient, &ApiClient::cardCreationFailed, this, [this](const QString &msg)
    {
        qDebug() << "Card creation failed: " << msg;
        //ui->registerWindowLabel->setText("Card creation failed: " + msg);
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

void createNewCardWindow::on_aTypeButton_triggered(QAction *arg1)
{

}

