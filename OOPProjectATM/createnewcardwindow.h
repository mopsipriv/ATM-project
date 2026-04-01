#ifndef CREATENEWCARDWINDOW_H
#define CREATENEWCARDWINDOW_H

#include <QWidget>

namespace Ui {
class createNewCardWindow;
}

class createNewCardWindow : public QWidget
{
    Q_OBJECT

public:
    explicit createNewCardWindow(QWidget *parent = nullptr);
    ~createNewCardWindow();

private slots:
    void on_confirmCButton_clicked();


    void on_aTypeButton_triggered(QAction *arg1);

private:
    Ui::createNewCardWindow *ui;
};

#endif //
