#ifndef CUSTOMERSERVICEWINDOW_H
#define CUSTOMERSERVICEWINDOW_H

#include <QWidget>

namespace Ui 
{
    class customerServiceWindow;
}

class customerServiceWindow : public QWidget
{
    Q_OBJECT

public:
    explicit customerServiceWindow(QWidget *parent = nullptr);
    ~customerServiceWindow();

private slots:
    void on_backserviceButton_clicked();

private:
    Ui::customerServiceWindow *ui;
};

#endif // CUSTOMERSERVICEWINDOW_H
