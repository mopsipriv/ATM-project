#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QJsonArray>

class ApiClient : public QObject
{
    Q_OBJECT

public:
    explicit ApiClient(QObject *parent = nullptr);

    void setToken(const QString &token);
    QString getToken() const;

    void login(const QString &cardNumber, const QString &pin);

    void registerUser(const QString &firstName, const QString &lastName, const QString &email, const QString &address, const QString &phoneNumber, const QString &password);

    void getAccountInfo(const QString &id_card);

signals:
    void loginSuccess(const QString &token);
    void loginFailed(const QString &message);

    void registerSuccess();
    void registerFailed(const QString &message);

    void accountInfoReceived(const QJsonArray &info);
    void accountInfoFailed(const QString &error);

private:
    QNetworkAccessManager *m_manager;
    QString m_token;
    QString m_baseUrl = "http://localhost:3000";

    QNetworkRequest makeRequest(const QString &path, bool withAuth = false);
};

#endif