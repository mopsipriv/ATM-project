#ifndef NEWOPERATIONWINDOW_H
#define NEWOPERATIONWINDOW_H

#include <QWidget>
#include <string>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>

namespace Ui {
class newOperationWindow;
}

class newOperationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newOperationWindow(QString &token, QWidget *parent = nullptr);
    ~newOperationWindow();


private slots:
    void on_chooseDebitBtn_clicked();

    void on_chooseCreditBtn_clicked();

    void on_WithdrawBtn_clicked();

    void on_DepositBtn_clicked();

    void on_backBtn_clicked();

    void on_backBtn1_clicked();

    void handleTimer();
    void resetTimer();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private:
    Ui::newOperationWindow *ui;
    ApiClient *apiClient;
    int accId;
    QString m_token;
    QString id_card;
    QJsonArray accountList;
    QTimer * pQtimer;
};

#endif // NEWOPERATIONWINDOW_H