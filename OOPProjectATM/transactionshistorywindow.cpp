#include "transactionshistorywindow.h"
#include "ui_transactionshistorywindow.h"

transactionsHistoryWindow::transactionsHistoryWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::transactionsHistoryWindow)
{
    ui->setupUi(this);
}

transactionsHistoryWindow::~transactionsHistoryWindow()
{
    delete ui;
}

void transactionsHistoryWindow::on_btnBackViewTransactionsHistory_clicked()
{

}

