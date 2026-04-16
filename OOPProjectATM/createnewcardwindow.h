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
    explicit createNewCardWindow(int userId, bool isFromRegister = false, const QString &token = "", QWidget *parent = nullptr);
    ~createNewCardWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private slots:
    void on_confirmCButton_clicked();
    void cancelCardCreationButtonClicked();
    void handleTimer();
    void resetTimer();

private:
    Ui::createNewCardWindow *ui;
    ApiClient *apiClient;
    int m_userId;
    bool m_isFromRegister;
    QTimer * pQtimer;
    QString m_token;
    QString m_cardNumber;
    RfidReader *m_rfidReader;
};

#endif // CREATENEWCARDWINDOW_H
