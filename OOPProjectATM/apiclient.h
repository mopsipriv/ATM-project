#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>

class ApiClient : public QObject
{
    Q_OBJECT  // required for signals/slots to work

public:
    static ApiClient& instance() {
        static ApiClient _instance;
        return _instance;
    }

    ApiClient(const ApiClient&) = delete;
    void operator=(const ApiClient&) = delete;

    void login(const QString &cardNumber, const QString &pin);

signals:
    // UI connects to these to know when results arrive
    void loginSuccess(const QString &token);
    void loginFailed(const QString &message);

private:
    explicit ApiClient(QObject *parent = nullptr);
    QNetworkAccessManager *m_manager;
    QString m_token;
    QString m_baseUrl = "http://localhost:3000";

    QNetworkRequest makeRequest(const QString &path, bool withAuth = false);
};

#endif
