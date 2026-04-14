#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>
#include "rfidreader.h"

namespace Ui
{
    class LoginWindow;
}

class LoginWindow : public QWidget
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private slots:
    void onLoginClicked();
    void handleTimer();
    void resetTimer();

signals:
    void sendTimeOut();

private:
    Ui::LoginWindow *ui;
    ApiClient *apiClient;
    QTimer * pQtimer;
    RfidReader *m_rfidReader;

};

#endif