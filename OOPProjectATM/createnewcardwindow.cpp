#include "createnewcardwindow.h"
#include "ui_createnewcardwindow.h"

createNewCardWindow::createNewCardWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::createNewCardWindow)
{
    ui->setupUi(this);
}

createNewCardWindow::~createNewCardWindow()
{
    delete ui;
}

void createNewCardWindow::on_confirmCButton_clicked()
{

}

void createNewCardWindow::on_aTypeButton_triggered(QAction *arg1)
{

}

