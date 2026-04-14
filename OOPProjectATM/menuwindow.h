#ifndef MENUWINDOW_H
#define MENUWINDOW_H

#include <QDialog>
#include <QJsonArray>
#include "apiclient.h"

namespace Ui 
{
    class menuwindow;
}

class menuwindow : public QDialog
{
    Q_OBJECT

public:
    explicit menuwindow(const QString &token, QWidget *parent = nullptr);
    ~menuwindow();

    void loadAccountInfo(const QString &id_card);

private slots:
    void on_historyButton_clicked();

    void on_customerButton_clicked();

    void onProfileButtonClicked();

    void on_operationButton_clicked();

    void on_balanceButton_clicked();

    void on_exitButton_clicked();

    void handleAccountInfoReceived(const QJsonArray &info);

    void handleAccountInfoFailed(const QString &error);

private:
    Ui::menuwindow *ui;
    ApiClient *apiClient;
    QString m_token;

    int m_id_account;
    int m_credit_id_account;
    int m_id_card;
    QString m_cardNumber;
    
};

#endif // MENUWINDOW_H