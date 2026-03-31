#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QWidget>
#include "apiclient.h"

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

private slots:
    void onLoginClicked();

private:
    Ui::LoginWindow *ui;
    ApiClient *apiClient;
};

#endif