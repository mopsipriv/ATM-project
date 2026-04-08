#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonArray>

class ApiClient : public QObject
{
    Q_OBJECT  // required for signals/slots to work

public:
    explicit ApiClient(QObject *parent = nullptr);

    // Provide the token for authenticated requests
    void setToken(const QString &token);
    QString getToken() const;

    void login(const QString &cardNumber, const QString &pin);
    void transactionHistory(int id_account,int offset);
    void withdrawTransaction(int id_account, int amount);

    void registerUser(const QString &firstName, const QString &lastName, const QString &email, const QString &address, const QString &phoneNumber, const QString &password);

    void createNewCard(const QString &cardNumber, const QString &accountType, const QString &pin, int userId, const QString &creditLimit);

signals:
    // UI connects to these to know when results arrive
    void loginSuccess(const QString &token);
    void loginFailed(const QString &message);
    void transactionHistorySuccess(const QJsonArray &items);
    void transactionHistoryFailed(const QString &message);

    void registerSuccess(const QJsonObject &responseData);
    void registerFailed(const QString &message);

    void cardCreationSuccess();
    void cardCreationFailed(const QString &message);

private:
    QNetworkAccessManager *m_manager;
    QString m_token;
    QString m_baseUrl = "http://localhost:3000";

    QNetworkRequest makeRequest(const QString &path, bool withAuth = false);
};

#endif
