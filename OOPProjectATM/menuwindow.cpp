#include "menuwindow.h"
#include "ui_menuwindow.h"

menuwindow::menuwindow(const QString &token, QWidget *parent) : QDialog(parent), ui(new Ui::menuwindow), m_token(token)
{
    ui->setupUi(this);

    // Initialize the API Client for menu operations
    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);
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

