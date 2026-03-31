#ifndef MENUWINDOW_H
#define MENUWINDOW_H

#include <QDialog>

namespace Ui {
class menuwindow;
}

class menuwindow : public QDialog
{
    Q_OBJECT

public:
    explicit menuwindow(QWidget *parent = nullptr);
    ~menuwindow();

private slots:
    void on_historyButton_clicked();

    void on_customerButton_clicked();

    void on_profileButton_clicked();

    void on_operationButton_clicked();

    void on_balanceButton_clicked();

    void on_exitButton_clicked();

private:
    Ui::menuwindow *ui;
};

#endif // MENUWINDOW_H
