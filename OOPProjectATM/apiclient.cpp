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

    connect(reply, &QNetworkReply::finished, this, this, reply 
    {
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

    connect(reply, &QNetworkReply::finished, this, this, reply
    {
        QJsonObject json = QJsonDocument::fromJson(reply->readAll()).object();
        if (reply->error() == QNetworkReply::NoError)
        {
            emit registerSuccess();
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

    connect(reply, &QNetworkReply::finished, this, this, reply {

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