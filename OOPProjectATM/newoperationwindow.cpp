#include "newoperationwindow.h"
#include "ui_newoperationwindow.h"

newOperationWindow::newOperationWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newOperationWindow)
{
    ui->setupUi(this);
}

newOperationWindow::~newOperationWindow()
{
    delete ui;
}
