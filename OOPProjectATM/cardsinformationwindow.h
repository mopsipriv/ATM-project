#ifndef CARDSINFORMATIONWINDOW_H
#define CARDSINFORMATIONWINDOW_H

#include <QWidget>

namespace Ui {
class cardsInformationWindow;
}

class cardsInformationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit cardsInformationWindow(QWidget *parent = nullptr);
    ~cardsInformationWindow();

private:
    Ui::cardsInformationWindow *ui;
};

#endif // CARDSINFORMATIONWINDOW_H
