#ifndef CUSTOMERSERVICEWINDOW_H
#define CUSTOMERSERVICEWINDOW_H

#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>

namespace Ui 
{
    class customerServiceWindow;
}

class customerServiceWindow : public QWidget
{
    Q_OBJECT

public:
    explicit customerServiceWindow(const QString &token, QWidget *parent = nullptr);
    ~customerServiceWindow();    

private slots:
    void on_backserviceButton_clicked();

private:
    Ui::customerServiceWindow *ui;
    QString m_token;
    ApiClient *apiClient;
};

#endif // CUSTOMERSERVICEWINDOW_H
