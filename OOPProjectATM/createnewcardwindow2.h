#ifndef CREATENEWCARDWINDOW2_H
#define CREATENEWCARDWINDOW2_H

#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>

namespace Ui 
{
    class createNewCardWindow2;
}

class createNewCardWindow2 : public QWidget
{
    Q_OBJECT

public:
    explicit createNewCardWindow2(int userId, QWidget *parent = nullptr);
    ~createNewCardWindow2();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private slots:
    void on_confirmCButton_clicked();
    void handleTimer();
    void resetTimer();

signals:
    void sendTimeOut();

private:
    Ui::createNewCardWindow2 *ui;
    ApiClient *apiClient;
    int m_userId;
    QTimer * pQtimer;
};

#endif // CREATENEWCARDWINDOW2_H
