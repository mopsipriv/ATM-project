#ifndef TRANSACTIONSHISTORYWINDOW_H
#define TRANSACTIONSHISTORYWINDOW_H

#include <QWidget>
#include <QTimer>
#include <QEvent>
#include "apiclient.h"

namespace Ui {
class transactionsHistoryWindow;
}

class transactionsHistoryWindow : public QWidget
{
    Q_OBJECT

public:
    explicit transactionsHistoryWindow(const QString &token, int accountId, int creditAccountId, QWidget *parent = nullptr);
    ~transactionsHistoryWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

signals:
    void sendTimeOut();

private slots:
    void on_btnBackViewTransactionsHistory_clicked();
    void on_btnNextViewTransactionsHistoryWindow_clicked();
    void on_btnBackTransactionsHistoryWindow_clicked();

    void handleTimer();
    void resetTimer();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

signals:
    void sendTimeOut();

private:
    QJsonArray m_allItems;
    int m_pendingRequests;
    Ui::transactionsHistoryWindow *ui;
    int currentPage;
    int id_account;
    ApiClient *apiClient;
    void loadTransactions();
    QString m_token;
    int id_credit_account;
    QTimer * pQtimer;
};

#endif // TRANSACTIONSHISTORYWINDOW_H
