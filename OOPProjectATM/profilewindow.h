#ifndef PROFILEWINDOW_H
#define PROFILEWINDOW_H

#include <QWidget>
#include "apiclient.h"

namespace Ui 
{
    class profileWindow;
}

class profileWindow : public QWidget
{
    Q_OBJECT

public:
    explicit profileWindow(QWidget *parent = nullptr);
    ~profileWindow();

private slots:
    void onSubmitChangeYourInfoClicked();

private:
    Ui::profileWindow *ui;
    ApiClient *apiClient;
};

#endif // PROFILEWINDOW_H
