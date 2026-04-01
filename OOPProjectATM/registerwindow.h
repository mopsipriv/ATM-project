#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QWidget>
#include "apiclient.h"

namespace Ui {
    class registerWindow;
}

class registerWindow : public QWidget
{
    Q_OBJECT

public:
    explicit registerWindow(QWidget *parent = nullptr);
    ~registerWindow();

private slots:
    void onSubmitRegisterClicked();

private:
    Ui::registerWindow *ui;
    ApiClient *apiClient;
};

#endif // REGISTERWINDOW_H
