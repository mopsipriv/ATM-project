#include "menuwindow.h"
#include "ui_menuwindow.h"

menuwindow::menuwindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::menuwindow)
{
    ui->setupUi(this);
}

menuwindow::~menuwindow()
{
    delete ui;
}

void menuwindow::on_historyButton_clicked()
{

}


void menuwindow::on_customerButton_clicked()
{

}


void menuwindow::on_profileButton_clicked()
{

}


void menuwindow::on_operationButton_clicked()
{

}


void menuwindow::on_balanceButton_clicked()
{

}


void menuwindow::on_exitButton_clicked()
{

}

