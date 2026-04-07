#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonObject>

class ApiClient : public QObject
{
    Q_OBJECT

public:
    explicit ApiClient(QObject *parent = nullptr);

    void setToken(const QString &token);
    QString getToken() const;

    // loginwindow.cpp käyttää
    void login(const QString &cardNumber, const QString &pin);

    // registerwindow.cpp käyttää
    void registerUser(const QString &firstName, const QString &lastName,
                      const QString &email, const QString &address,
                      const QString &phoneNumber, const QString &password);

    // menuwindow.cpp käyttää
    void getAccountInfo(const QString &id_card);

    // createnewcardwindow.cpp käyttää
    void createNewCard(const QString &cardNumber, const QString &accountType,
                       const QString &pin, int userId, const QString &creditLimit);

    // transactionshistorywindow.cpp käyttää
    void transactionHistory(int id_account, int offset);

    // newdepositwindow.cpp käyttää
    void deposit(int id_account, double amount);

signals:
    // loginwindow.cpp
    void loginSuccess(const QString &token);
    void loginFailed(const QString &message);

    // registerwindow.cpp — TÄRKEÄ: QJsonObject parametri mukana
    void registerSuccess(const QJsonObject &responseData);
    void registerFailed(const QString &message);

    // menuwindow.cpp
    void accountInfoReceived(const QJsonArray &info);
    void accountInfoFailed(const QString &error);

    // createnewcardwindow.cpp
    void cardCreationSuccess();
    void cardCreationFailed(const QString &message);

    // transactionshistorywindow.cpp
    void transactionHistorySuccess(const QJsonArray &items);
    void transactionHistoryFailed(const QString &message);

    //newdepositwindow.cpp
    void depositSuccess(const QString &message);
    void depositeFailed(const QString &message);

private:
    QNetworkAccessManager *m_manager;
    QString m_token;
    QString m_baseUrl = "http://localhost:3000";

    QNetworkRequest makeRequest(const QString &path, bool withAuth = false);
};

#endif