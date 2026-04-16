#ifndef NEWWITHDRAWWINDOW_H
#define NEWWITHDRAWWINDOW_H

#include "newoperationwindow.h"
#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>

namespace Ui {
class newWithdrawWindow;
}

class newWithdrawWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newWithdrawWindow(QString &token, int &id_account, QWidget *parent = nullptr);
    ~newWithdrawWindow();

    //void setAccType(QString type);
    void setWithdrawSum(int sum);
    int state = 1;

private slots:
    void on_twentyButton_clicked();

    void on_fortyButton_clicked();

    void on_fiftyButton_clicked();

    void on_hundredButton_clicked();

    void on_anotherButton_clicked();

    void on_cancelButton_clicked();

    void on_continueButton_clicked();

    void on_clearButton_clicked();

    void on_confirmSumButton_clicked();

    void on_confirmpinButton_clicked();

    void on_cancelpinButton_clicked();

    void on_cancelOtrBtn_clicked();

    void handleTimer();
    void resetTimer();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private:
    Ui::newWithdrawWindow *ui;
    ApiClient *apiClient;
    int withDrawSum = 0;
    QString m_token;
    QString cardNumber;
    int m_idAccount;
    QString id_card;
    QTimer * pQtimer;
};

#endif // NEWWITHDRAWWINDOW_H
