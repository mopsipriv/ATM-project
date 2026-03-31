#include "customerservicewindow.h"
#include "ui_customerservicewindow.h"

customerServiceWindow::customerServiceWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::customerServiceWindow)
{
    ui->setupUi(this);
}

customerServiceWindow::~customerServiceWindow()
{
    delete ui;
}

void customerServiceWindow::on_backserviceButton_clicked()
{

}

