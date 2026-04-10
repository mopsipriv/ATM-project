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
    explicit operationConfirmationWindow(const QString &token, QWidget *parent = nullptr);
    ~operationConfirmationWindow();

private:
    Ui::operationConfirmationWindow *ui;
    QTimer *pQtimer;
    QString m_token;

private slots:
    void handleTimer();
};

#endif // OPERATIONCONFIRMATIONWINDOW_H
