#ifndef OPERATIONCONFIRMATIONWINDOW_H
#define OPERATIONCONFIRMATIONWINDOW_H

#include <QWidget>
#include <QTimer>

namespace Ui {
class operationConfirmationWindow;
}

class operationConfirmationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit operationConfirmationWindow(const QString &token, const QString &operationType, const QString &amount, QWidget *parent = nullptr);
    ~operationConfirmationWindow();

private:
    Ui::operationConfirmationWindow *ui;
    QTimer *pQtimer;
    QString m_token;
    QString m_operationType;
    QString m_amount;
    QTimer *m_countdownTimer;
    int m_secondsLeft;


private slots:
    void handleTimer();
};

#endif // OPERATIONCONFIRMATIONWINDOW_H
