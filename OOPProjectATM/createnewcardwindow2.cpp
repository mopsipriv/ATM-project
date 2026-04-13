#include "createnewcardwindow2.h"
#include "ui_createnewcardwindow2.h"
#include "loginwindow.h"
#include "mainwindow.h"
#include <QEvent>

createNewCardWindow2::createNewCardWindow2(int userId, QWidget *parent) : QWidget(parent), ui(new Ui::createNewCardWindow2), m_userId(userId)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &createNewCardWindow2::handleTimer);

    this->installEventFilter(this);
    resetTimer();

    connect(ui->confirmCardButton, &QPushButton::clicked, this, &createNewCardWindow2::resetTimer);
    connect(ui->accountTypeComboBox, &QComboBox::currentTextChanged, this, &createNewCardWindow2::resetTimer);
    connect(ui->scanCardEdit, &QLineEdit::textChanged, this, &createNewCardWindow2::resetTimer);
    connect(ui->newPinEdit, &QLineEdit::textChanged, this, &createNewCardWindow2::resetTimer);
    connect(ui->creditLimitEdit, &QLineEdit::textChanged, this, &createNewCardWindow2::resetTimer);

    connect(ui->confirmCardButton, &QPushButton::clicked, this, &createNewCardWindow2::on_confirmCButton_clicked);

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
        ui->createNewCardWindow2Label->setText("Card creation successful!");
        qDebug() << "Card creation successful!";
        
        LoginWindow *loginWin = new LoginWindow();
        loginWin->show();
        this->hide();
    });

    connect(apiClient, &ApiClient::cardCreationFailed, this, [this](const QString &msg)
    {
        qDebug() << "Card creation failed: " << msg;
        ui->createNewCardWindow2Label->setText("Card creation failed: " + msg);
    });
}

void createNewCardWindow2::on_confirmCButton_clicked()
{
    QString newCardNumber = ui->scanCardEdit->text();
    QString selectedAccountType = ui->accountTypeComboBox->currentText();
    QString newPin = ui->newPinEdit->text();
    QString creditLimit = ui->creditLimitEdit->text();
    pQtimer->stop();

    if (newCardNumber.isEmpty() || selectedAccountType.isEmpty() || newPin.isEmpty())
    {
        ui->createNewCardWindow2Label->setText("Please enter all required fields");
        return;
    }

    ui->createNewCardWindow2Label->setText("Registering in...");
    apiClient->createNewCard(newCardNumber, selectedAccountType, newPin, m_userId, creditLimit);
}

void createNewCardWindow2::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void createNewCardWindow2::handleTimer(){
    pQtimer->stop();
    emit sendTimeOut();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->close();
}

bool createNewCardWindow2::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}

createNewCardWindow2::~createNewCardWindow2()
{
    delete ui;
}



