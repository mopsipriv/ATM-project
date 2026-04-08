#ifndef NEWOPERATIONWINDOW_H
#define NEWOPERATIONWINDOW_H

#include <QWidget>
#include <string>

namespace Ui {
class newOperationWindow;
}

class newOperationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newOperationWindow(QString &token, QWidget *parent = nullptr);
    ~newOperationWindow();

    void setAccType(QString type);

private slots:
    void on_chooseDebitBtn_clicked();

    void on_chooseCreditBtn_clicked();

    void on_WithdrawBtn_clicked();

    void on_DepositBtn_clicked();

private:
    Ui::newOperationWindow *ui;
    QString accType;
    QString m_token;
};

#endif // NEWOPERATIONWINDOW_H
