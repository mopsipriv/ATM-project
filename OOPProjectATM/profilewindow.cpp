#include "profilewindow.h"
#include "ui_profilewindow.h"
#include "menuwindow.h"
#include "mainwindow.h"
#include <QEvent>

profileWindow::profileWindow(const QString &token, QWidget *parent) : QWidget(parent), ui(new Ui::profileWindow), m_token(token)
{
    ui->setupUi(this);
    ui->infoChangeSuccessLabel->hide();

    this->setStyleSheet(R"(
    QDialog#profileWindow, QWidget#profileWindow {
        background-color: #0f172a;
    }

    #profileWindow {
        background-color: #0f172a;
    }

    QLabel {
        color: #94a3b8;
        background: transparent;
        font-family: 'Segoe UI', sans-serif;
    }

    QLineEdit {
        background-color: #1e293b;
        color: #f1f5f9;
        border: 1px solid #334155;
        border-radius: 6px;
        padding: 8px;
        selection-background-color: #3b82f6;
    }

    QLineEdit:focus {
        border: 1px solid #3b82f6;
    }

    QPushButton#changeYourInfoButton {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 12px;
        font-weight: bold;
    }

    QPushButton#changeYourInfoButton:hover {
        background-color: #2563eb;
    }

    QPushButton#changeYourInfoButton:disabled {
        background-color: #475569;
        color: #94a3b8;
    }

    QPushButton#profileWindowBackButton {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
    }

    QPushButton#profileWindowBackButton:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
)");

    /*
     *     QPushButton#profileWindowBackButton:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
        background-color: #1e293b;*/

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    pQtimer = new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &profileWindow::handleTimer);
    connect(ui->changeYourInfoButton, &QPushButton::clicked, this, &profileWindow::resetTimer);
    connect(ui->fNameLabel, &QLineEdit::textChanged, this, &profileWindow::resetTimer);
    connect(ui->lNameLabel, &QLineEdit::textChanged, this, &profileWindow::resetTimer);
    connect(ui->eMailLabel, &QLineEdit::textChanged, this, &profileWindow::resetTimer);
    connect(ui->addressLabel, &QLineEdit::textChanged, this, &profileWindow::resetTimer);
    connect(ui->phoneNumberLabel, &QLineEdit::textChanged, this, &profileWindow::resetTimer);
    connect(ui->passwordLabel, &QLineEdit::textChanged, this, &profileWindow::resetTimer);


    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);
    
    if (!payloadObj.isEmpty())
    {
        int id_user = payloadObj["id_user"].toInt();
        
        // Send the actual ID to backend
        apiClient->getUserInfo(QString::number(id_user));
    }
    
    connect(apiClient, &ApiClient::userInfoReceived, this, &profileWindow::handleUserInfoReceived);
    connect(apiClient, &ApiClient::userInfoFailed, this, &profileWindow::handleUserInfoFailed);

    connect(ui->changeYourInfoButton, &QPushButton::clicked, this, &profileWindow::onSubmitChangeYourInfoClicked);
    ui->changeYourInfoButton->setEnabled(false);

    connect(ui->fNameLabel, &QLineEdit::textChanged, this, &profileWindow::checkAnyFieldModified);
    connect(ui->lNameLabel, &QLineEdit::textChanged, this, &profileWindow::checkAnyFieldModified);
    connect(ui->eMailLabel, &QLineEdit::textChanged, this, &profileWindow::checkAnyFieldModified);
    connect(ui->addressLabel, &QLineEdit::textChanged, this, &profileWindow::checkAnyFieldModified);
    connect(ui->phoneNumberLabel, &QLineEdit::textChanged, this, &profileWindow::checkAnyFieldModified);
    connect(ui->passwordLabel, &QLineEdit::textChanged, this, &profileWindow::checkAnyFieldModified);

    connect(ui->profileWindowBackButton, &QPushButton::clicked, this, [this]() 
    {
        pQtimer->stop();

        menuwindow *menuWin = new menuwindow(m_token);
        
        QJsonObject payloadObj;
        apiClient->decodeJwtToken(m_token, payloadObj);
        
        if (!payloadObj.isEmpty())
        {
            // Note: Since this is id_card, we convert it to string as expected by loadAccountInfo
            QString id_card_str = QString::number(payloadObj["id_card"].toInt());
            
            // 4. Load the data using id_card
            menuWin->loadAccountInfo(id_card_str);
        }
        
        menuWin->show();
        this->close();
    });
}

void profileWindow::handleUserInfoReceived(const QJsonObject &user)
{
    if (user.isEmpty())
    {
        qDebug() << "userInfoReceived but info is empty!";
        return;
    }

    QString firstName = user["fname"].toString();
    QString lastName = user["lname"].toString();
    QString email = user["email"].toString();
    QString address = user["address"].toString();
    QString phoneNumber = user["phone_number"].toString();

    ui->fNameLabel->setText(firstName);
    ui->lNameLabel->setText(lastName);
    ui->eMailLabel->setText(email);
    ui->addressLabel->setText(address);
    ui->phoneNumberLabel->setText(phoneNumber);
}

void profileWindow::handleUserInfoFailed(const QString &error)
{
    qDebug() << "userInfoFailed! Error:" << error;
}

void profileWindow::checkAnyFieldModified()
{
    bool hasChanges = ui->fNameLabel->isModified() || ui->lNameLabel->isModified() || ui->eMailLabel->isModified() || ui->addressLabel->isModified() || ui->phoneNumberLabel->isModified() || ui->passwordLabel->isModified();

    ui->changeYourInfoButton->setEnabled(hasChanges);
}

void profileWindow::onSubmitChangeYourInfoClicked()
{
    // Gather the text from the inputs if there are changes
    QString updatedFirstName = ui->fNameLabel->text();
    QString updatedLastName = ui->lNameLabel->text();
    QString updatedEmail = ui->eMailLabel->text();
    QString updatedAddress = ui->addressLabel->text();
    QString updatedPhone = ui->phoneNumberLabel->text();
    QString updatedPassword = "";

    if (ui->passwordLabel->isModified() && !ui->passwordLabel->text().isEmpty())
    {
        updatedPassword = ui->passwordLabel->text();
    }
    
    // Send the updated data to the backend
    apiClient->changeUserInfo(updatedFirstName, updatedLastName, updatedEmail, updatedAddress, updatedPhone, updatedPassword);
    
    ui->passwordLabel->clear();
    //ui->passwordLabel->setModified(false);
    ui->changeYourInfoButton->setEnabled(false);
    ui->infoChangeSuccessLabel->show();
}

void profileWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void profileWindow::handleTimer(){
    pQtimer->stop();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->hide();
}

bool profileWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}


profileWindow::~profileWindow()
{
    delete ui;
}