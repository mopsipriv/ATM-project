#ifndef TRANSACTIONSHISTORYWINDOW_H
#define TRANSACTIONSHISTORYWINDOW_H

#include <QWidget>

namespace Ui {
class transactionsHistoryWindow;
}

class transactionsHistoryWindow : public QWidget
{
    Q_OBJECT

public:
    explicit transactionsHistoryWindow(QWidget *parent = nullptr);
    ~transactionsHistoryWindow();

private:
    Ui::transactionsHistoryWindow *ui;
};

#endif // TRANSACTIONSHISTORYWINDOW_H
