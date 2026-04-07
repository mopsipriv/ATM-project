#include "profilewindow.h"
#include "ui_profilewindow.h"

profileWindow::profileWindow(QWidget *parent) : QWidget(parent), ui(new Ui::profileWindow)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);

    connect(ui->changeYourInfoButton, &QPushButton::clicked, this, &profileWindow::onSubmitChangeYourInfoClicked);
}

profileWindow::~profileWindow()
{
    delete ui;
}


void profileWindow::onSubmitChangeYourInfoClicked()
{
    
}