#include "apiclient.h"
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

ApiClient::ApiClient(QObject *parent) : QObject(parent), m_manager(new QNetworkAccessManager(this))
{

}

void ApiClient::setToken(const QString &token)
{
    m_token = token;
}

QString ApiClient::getToken() const
{
    return m_token;
}

QNetworkRequest ApiClient::makeRequest(const QString &path, bool withAuth)
{
    QNetworkRequest req(QUrl(m_baseUrl + path));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    if (withAuth)
    {
        req.setRawHeader("Authorization", ("Bearer " + m_token).toUtf8());
    }
    return req;
}

void ApiClient::login(const QString &cardNumber, const QString &pin)
{
    QJsonObject body;
    body["card_number"] = cardNumber;
    body["pin"] = pin;

    QNetworkReply *reply = m_manager->post(makeRequest("/login"), QJsonDocument(body).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
        if (reply->error() == QNetworkReply::NoError) 
        {
            m_token = json["token"].toString();
            emit loginSuccess(m_token);
        } 
        else 
        {
            emit loginFailed(json["message"].toString());
        }
        reply->deleteLater();
    });
}

<<<<<<< HEAD
void ApiClient::transactionHistory(int id_account, int offset){
    QNetworkReply *reply=m_manager->get(makeRequest("/logs/"+QString::number(id_account)+"?offset="+QString::number(offset),true));

    connect(reply,&QNetworkReply::finished,this, [this,reply](){
        QJsonObject json=QJsonDocument::fromJson(reply->readAll()).object();
        if(reply->error()==QNetworkReply::NoError){
            QJsonArray items=json["items"].toArray();
            emit transactionHistorySuccess(items);
        }
        else{
            emit transactionHistoryFailed(json["message"].toString());
        }
        reply->deleteLater();
    });
}

void ApiClient::withdrawTransaction(int id_account, int amount){

    QJsonObject body;
    body["id_account"] = id_account;
    body["amount"] = amount;

    QNetworkReply *reply = m_manager->post(makeRequest("/transactions/withdraw"), QJsonDocument(body).toJson());


    connect(reply, &QNetworkReply::finished, [this,reply]()
    {


        if(reply->error() == QNetworkReply::NoError){
            QByteArray data = reply->readAll();
            QJsonObject json = QJsonDocument::fromJson(data).object();
           // QJsonDocument json = data.object();
            qDebug() << "Palvelimen vastaus: " << data;
        }
        else{
            qDebug() << "Virhe nostossa:" << reply->errorString();
        }
        reply->deleteLater();
    });

}

=======
>>>>>>> ca3b1c73ed41662751a00e41591ade79641a1799
void ApiClient::registerUser(const QString &firstName, const QString &lastName, const QString &email, const QString &address, const QString &phoneNumber, const QString &password)
{
    QJsonObject body;
    body["fname"] = firstName;
    body["lname"] = lastName;
    body["address"] = address;
    body["phone_number"] = phoneNumber;
    body["email"] = email;
    body["password"] = password;

    QNetworkReply *reply = m_manager->post(makeRequest("/users"), QJsonDocument(body).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
        if (reply->error() == QNetworkReply::NoError)
        {
            emit registerSuccess(json);
        }
        else
        {
            emit registerFailed(json["message"].toString());
        }
        reply->deleteLater();
    });
}

void ApiClient::getAccountInfo(const QString &id_card)
{
    QNetworkReply *reply = m_manager->get(makeRequest("/accounts/info/" + id_card, true));

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {

        QByteArray response = reply->readAll();

        QJsonArray jsonArr = QJsonDocument::fromJson(response).array();

        if (reply->error() == QNetworkReply::NoError)
        {
            emit accountInfoReceived(jsonArr);
        }
        else
        {
            QJsonObject errObj = QJsonDocument::fromJson(response).object();
            emit accountInfoFailed(errObj.value("message").toString());
        }

        reply->deleteLater();
    });
}

void ApiClient::createNewCard(const QString &cardNumber, const QString &accountType, const QString &pin, int userId, const QString &creditLimit)
{
    QJsonObject body;
    body["card_number"] = cardNumber;
    body["pin"] = pin;
    body["id_user"] = userId;

    QNetworkReply *reply = m_manager->post(makeRequest("/cards", true), QJsonDocument(body).toJson());

    connect(reply, &QNetworkReply::finished, this, [this, reply, accountType, creditLimit, userId]() {
        QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
        if (reply->error() == QNetworkReply::NoError)
        {
            int newCardId = json.value("id_card").toInt();
            QString endpoint = "/accounts/" + QString::number(newCardId) + "/info";

            if (accountType == "Debit and Credit") 
            {
                // First request for Debit
                QJsonObject debitBody;
                debitBody["account_type"] = "Debit";
                debitBody["balance"] = 0;
                debitBody["credit_limit"] = 0;
                debitBody["id_user"] = userId;
                
                QNetworkReply *debitReply = m_manager->post(makeRequest(endpoint, true), QJsonDocument(debitBody).toJson());
                
                connect(debitReply, &QNetworkReply::finished, this, [this, debitReply, endpoint, creditLimit, userId]() 
                {
                    if (debitReply->error() == QNetworkReply::NoError) 
                    {
                        // On successful Debit creation, do the second request for Credit
                        QJsonObject creditBody;
                        creditBody["account_type"] = "Credit";
                        creditBody["balance"] = 0;
                        creditBody["credit_limit"] = creditLimit.toInt();
                        creditBody["id_user"] = userId;
                        
                        QNetworkReply *creditReply = m_manager->post(makeRequest(endpoint, true), QJsonDocument(creditBody).toJson());
                        
                        connect(creditReply, &QNetworkReply::finished, this, [this, creditReply]() 
                        {
                            if (creditReply->error() == QNetworkReply::NoError) 
                            {
                                emit cardCreationSuccess(); // Both succeeded
                            } 
                            else 
                            {
                                QJsonObject errJson = QJsonDocument::fromJson(creditReply->readAll()).object();
                                emit cardCreationFailed("Credit account creation failed: " + errJson.value("message").toString());
                            }
                            creditReply->deleteLater();
                        });
                    } 
                    else 
                    {
                        QJsonObject errJson = QJsonDocument::fromJson(debitReply->readAll()).object();
                        emit cardCreationFailed("Debit account creation failed: " + errJson.value("message").toString());
                    }
                    debitReply->deleteLater();
                });
            } 
            else 
            {
                // 2. Prepare the standard single API request (Debit or Credit)
                QJsonObject accountBody;
                accountBody["account_type"] = accountType;
                accountBody["balance"] = 0;
                accountBody["credit_limit"] = creditLimit.toInt();
                accountBody["id_user"] = userId;
                
                QNetworkReply *accountReply = m_manager->post(makeRequest(endpoint, true), QJsonDocument(accountBody).toJson());
                
                // 3. Listen for the API request to finish
                connect(accountReply, &QNetworkReply::finished, this, [this, accountReply]() 
                {
                    QJsonObject accJson = QJsonDocument::fromJson(accountReply->readAll()).object();
                    if (accountReply->error() == QNetworkReply::NoError)
                    {
                        emit cardCreationSuccess();
                    }
                    else
                    {
                        emit cardCreationFailed("Account creation failed: " + accJson.value("message").toString());
                    }
                    accountReply->deleteLater();
                });
            }
        }
        else
        {
            emit cardCreationFailed(json.value("message").toString());
        }
        reply->deleteLater();
    });
}

void ApiClient::transactionHistory(int id_account, int offset)
{
    QNetworkReply *reply = m_manager->get(makeRequest("/logs/" + QString::number(id_account) + "?offset=" + QString::number(offset), true));

    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
        if (reply->error() == QNetworkReply::NoError)
        {
            QJsonArray items = json["items"].toArray();
            emit transactionHistorySuccess(items);
        }
        else
        {
            emit transactionHistoryFailed(json["message"].toString());
        }
        reply->deleteLater();
    });
}