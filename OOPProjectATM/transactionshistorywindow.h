#ifndef TRANSACTIONSHISTORYWINDOW_H
#define TRANSACTIONSHISTORYWINDOW_H

#include <QWidget>
#include "apiclient.h"

namespace Ui {
class transactionsHistoryWindow;
}

class transactionsHistoryWindow : public QWidget
{
    Q_OBJECT

public:
    explicit transactionsHistoryWindow(const QString &token, int accountId, QWidget *parent = nullptr);
    ~transactionsHistoryWindow();

private slots:
    void on_btnBackViewTransactionsHistory_clicked();

    void on_btnNextViewTransactionsHistoryWindow_clicked();

    void on_btnBackTransactionsHistoryWindow_clicked();

private:
    Ui::transactionsHistoryWindow *ui;
    int currentPage;
    int id_account;
    ApiClient *apiClient;
    void loadTransactions();
    QString m_token;
};

#endif // TRANSACTIONSHISTORYWINDOW_H
