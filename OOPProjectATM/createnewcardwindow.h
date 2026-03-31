#ifndef CREATENEWCARDWINDOW_H
#define CREATENEWCARDWINDOW_H

#include <QWidget>

namespace Ui {
class createNewClassWindow;
}

class createNewClassWindow : public QWidget
{
    Q_OBJECT

public:
    explicit createNewClassWindow(QWidget *parent = nullptr);
    ~createNewClassWindow();

private slots:
    void on_confirmCButton_clicked();


    void on_aTypeButton_triggered(QAction *arg1);

private:
    Ui::createNewClassWindow *ui;
};

#endif //
