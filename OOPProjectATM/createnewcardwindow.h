#ifndef CREATENEWCARDWINDOW_H
#define CREATENEWCARDWINDOW_H

#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>
#include "rfidreader.h"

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

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private slots:
    void on_confirmCButton_clicked();
    void handleTimer();
    void resetTimer();

signals:
    void sendTimeOut();

private:
    Ui::createNewCardWindow *ui;
    ApiClient *apiClient;
    int m_userId;
    QTimer * pQtimer;
    RfidReader *m_rfidReader;
};

#endif // CREATENEWCARDWINDOW_H
