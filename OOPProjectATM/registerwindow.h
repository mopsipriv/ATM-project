#ifndef REGISTERWINDOW_H
#define REGISTERWINDOW_H

#include <QWidget>
#include "apiclient.h"
#include <QTimer>
#include <QEvent>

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

    void handleTimer();
    void resetTimer();

protected:
    bool eventFilter(QObject *obj, QEvent *event)override;

private:
    Ui::registerWindow *ui;
    ApiClient *apiClient;
    QTimer * pQtimer;
};

#endif // REGISTERWINDOW_H
