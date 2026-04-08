#ifndef PROFILEWINDOW_H
#define PROFILEWINDOW_H

#include <QWidget>
#include "apiclient.h"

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

private slots:
    void onSubmitChangeYourInfoClicked();

    void handleUserInfoReceived(const QJsonObject &user);
    void handleUserInfoFailed(const QString &error);

    void checkAnyFieldModified();

private:
    Ui::profileWindow *ui;
    ApiClient *apiClient;
    QString m_token;
};

#endif // PROFILEWINDOW_H
