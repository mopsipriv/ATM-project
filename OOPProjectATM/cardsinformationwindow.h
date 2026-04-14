#ifndef CARDSINFORMATIONWINDOW_H
#define CARDSINFORMATIONWINDOW_H

#include <QWidget>
#include <QJsonArray>
#include "apiclient.h"

namespace Ui {
class cardsInformationWindow;
}

class cardsInformationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit cardsInformationWindow(const QString &token, const QString &cardId, QWidget *parent = nullptr);
    ~cardsInformationWindow();

private slots:
    void handleAccountInfoReceived(const QJsonArray &info);
    void handleAccountInfoFailed(const QString &error);
    void BackCardsInfoWindowButton();

private:
    Ui::cardsInformationWindow *ui;
    ApiClient *apiClient;

    QString m_token;
    QString m_cardId;
};

#endif