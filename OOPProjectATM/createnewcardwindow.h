#ifndef CREATENEWCARDWINDOW_H
#define CREATENEWCARDWINDOW_H

#include <QWidget>
#include "apiclient.h"

namespace Ui 
{
    class createNewCardWindow;
}

class createNewCardWindow : public QWidget
{
    Q_OBJECT

public:
    explicit createNewCardWindow(int userId, QWidget *parent = nullptr);
    ~createNewCardWindow();

private slots:
    void on_confirmCButton_clicked();
    void on_aTypeButton_triggered(QAction *arg1);

private:
    Ui::createNewCardWindow *ui;
    ApiClient *apiClient;
    int m_userId;
};

#endif // CREATENEWCARDWINDOW_H
