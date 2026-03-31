#include "createnewcardwindow.h"
#include "ui_createnewcardwindow.h"

createNewClassWindow::createNewClassWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::createNewClassWindow)
{
    ui->setupUi(this);
}

createNewClassWindow::~createNewClassWindow()
{
    delete ui;
}

void createNewClassWindow::on_confirmCButton_clicked()
{

}

void createNewClassWindow::on_aTypeButton_triggered(QAction *arg1)
{

}

