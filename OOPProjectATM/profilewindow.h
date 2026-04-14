#ifndef PROFILEWINDOW_H
#define PROFILEWINDOW_H

#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>

namespace Ui 
{
    class profileWindow;
}

class profileWindow : public QWidget
{
    Q_OBJECT

public:
    explicit profileWindow(const QString &token, QWidget *parent = nullptr);
    ~profileWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private slots:
    void onSubmitChangeYourInfoClicked();

    void handleUserInfoReceived(const QJsonObject &user);
    void handleUserInfoFailed(const QString &error);

    void checkAnyFieldModified();

    void handleTimer();
    void resetTimer();

private:
    Ui::profileWindow *ui;
    ApiClient *apiClient;
    QString m_token;
    QTimer * pQtimer;
};

#endif // PROFILEWINDOW_H
