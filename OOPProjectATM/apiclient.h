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

    void decodeJwtToken(const QString &token, QJsonObject &payloadObj);

    void login(const QString &cardNumber, const QString &pin);
    void transactionHistory(int id_account,int offset);
    void withdrawTransaction(int id_account, int amount);


    void registerUser(const QString &firstName, const QString &lastName, const QString &email, const QString &address, const QString &phoneNumber, const QString &password);

    void getAccountInfo(const QString &id_card);
    void getUserInfo(const QString &id_user);

    void createNewCard(const QString &cardNumber, const QString &accountType, const QString &pin, int userId, const QString &creditLimit);


    // newdepositwindow.cpp käyttää
    void deposit(int id_account, const QString &amount);

    void changeUserInfo(const QString &firstName, const QString &lastName, const QString &email, const QString &address, const QString &phoneNumber, const QString &password);

    void deleteUser(const QString &id_user);

signals:
    // loginwindow.cpp
    void loginSuccess(const QString &token);
    void loginFailed(const QString &message);

    // registerwindow.cpp 
    void registerSuccess(const QJsonObject &responseData);
    void registerFailed(const QString &message);

    // menuwindow.cpp
    void accountInfoReceived(const QJsonArray &info);
    void accountInfoFailed(const QString &error);
    void userInfoReceived(const QJsonObject &info);
    void userInfoFailed(const QString &error);

    // createnewcardwindow.cpp
    void cardCreationSuccess();
    void cardCreationFailed(const QString &message);

    // transactionshistorywindow.cpp
    void transactionHistorySuccess(const QJsonArray &items);
    void transactionHistoryFailed(const QString &message);

    //newdepositwindow.cpp
    void depositSuccess(const QString &message);
    void depositFailed(const QString &message);

    // profilewindow.cpp
    void userInfoChangeSuccess(const QString &message);
    void userInfoChangeFailed(const QString &message);

    void deleteUserSuccess(const QString &message);
    void deleteUserFailed(const QString &message);
    //newwithdrawwindow.cpp
    void withdrawSuccesful(const QString &message);
    void withdrawFailed(const QString &message);

private:
    QNetworkAccessManager *m_manager;
    QString m_token;
    QString m_baseUrl = "http://localhost:3000";

    QNetworkRequest makeRequest(const QString &path, bool withAuth = false);
};

#endif