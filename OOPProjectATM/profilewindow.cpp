#include "profilewindow.h"
#include "ui_profilewindow.h"
#include "menuwindow.h"

profileWindow::profileWindow(const QString &token, QWidget *parent) : QWidget(parent), ui(new Ui::profileWindow), m_token(token)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    // 1. Split the JWT token into its 3 parts: Header, Payload, Signature
    QStringList tokenParts = m_token.split('.');

    if (tokenParts.length() >= 2)
    {
        // 2. Base64 decode the payload (the second part)
        QByteArray payloadBase64 = tokenParts[1].toUtf8();
        // Base64UrlEncoding is needed because JWT uses URL-safe base64 without padding 
        QByteArray decodedPayload = QByteArray::fromBase64(payloadBase64, QByteArray::Base64UrlEncoding);
        
        // 3. Convert JSON into QJsonObject and extract id_user
        QJsonDocument jsonDoc = QJsonDocument::fromJson(decodedPayload);
        QJsonObject jsonObj = jsonDoc.object();
        
        int id_user = jsonObj["id_user"].toInt();
        
        // 4. Send the actual ID to backend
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

    connect(ui->profileWindowBackButton, &QPushButton::clicked, this, [this]() {
        menuwindow *menuWin = new menuwindow(m_token);
        
        // 1. Split the JWT token
        QStringList tokenParts = m_token.split('.');
        if (tokenParts.length() >= 2)
        {
            // 2. Decode the payload
            QByteArray payloadBase64 = tokenParts[1].toUtf8();
            QByteArray decodedPayload = QByteArray::fromBase64(payloadBase64, QByteArray::Base64UrlEncoding);
            
            // 3. Convert JSON to extract id_card
            QJsonDocument jsonDoc = QJsonDocument::fromJson(decodedPayload);
            QJsonObject jsonObj = jsonDoc.object();
            
            // Note: Since this is id_card, we convert it to string as expected by loadAccountInfo
            QString id_card_str = QString::number(jsonObj["id_card"].toInt());
            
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
}

profileWindow::~profileWindow()
{
    delete ui;
}