#ifndef NEWOPERATIONWINDOW_H
#define NEWOPERATIONWINDOW_H

#include <QWidget>

namespace Ui {
class newOperationWindow;
}

class newOperationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit newOperationWindow(QWidget *parent = nullptr);
    ~newOperationWindow();

private:
    Ui::newOperationWindow *ui;
};

#endif // NEWOPERATIONWINDOW_H
