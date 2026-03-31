#include "operationconfirmationwindow.h"
#include "ui_operationconfirmationwindow.h"

operationConfirmationWindow::operationConfirmationWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::operationConfirmationWindow)
{
    ui->setupUi(this);
}

operationConfirmationWindow::~operationConfirmationWindow()
{
    delete ui;
}
