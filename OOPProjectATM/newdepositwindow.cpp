#include "newdepositwindow.h"
#include "ui_newdepositwindow.h"
#include "newoperationwindow.h"

newDepositWindow::newDepositWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::newDepositWindow)
{
    ui->setupUi(this);
}

newDepositWindow::~newDepositWindow()
{
    delete ui;
}

/*
void newDepositWindow::setAccType(QString type) {
    accType = type;
}*/
