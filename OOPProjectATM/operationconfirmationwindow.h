#ifndef OPERATIONCONFIRMATIONWINDOW_H
#define OPERATIONCONFIRMATIONWINDOW_H

#include <QWidget>

namespace Ui {
class operationConfirmationWindow;
}

class operationConfirmationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit operationConfirmationWindow(QWidget *parent = nullptr);
    ~operationConfirmationWindow();

private:
    Ui::operationConfirmationWindow *ui;
};

#endif // OPERATIONCONFIRMATIONWINDOW_H
