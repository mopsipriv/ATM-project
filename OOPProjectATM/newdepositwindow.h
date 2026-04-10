#ifndef NEWDEPOSITWINDOW_H
#define NEWDEPOSITWINDOW_H

#include "newoperationwindow.h"
#include <QWidget>
#include "apiclient.h"

namespace Ui 
{
    class newDepositWindow;
}

class newDepositWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newDepositWindow(const QString &token, int accountId, QWidget *parent = nullptr);
    ~newDepositWindow();

    //void setAccType(QString type);

private slots:

    void on_backButton_clicked();

    void on_btnConfirmDeposit_clicked();

private:
    Ui::newDepositWindow *ui;
    ApiClient *apiClient;
    QString m_token;
    int id_account;
    QString m_amount;


};

#endif // NEWDEPOSITWINDOW_H
