#include "registerwindow.h"
#include "ui_registerwindow.h"
#include "mainwindow.h"

registerWindow::registerWindow(QWidget *parent): QWidget(parent), ui(new Ui::registerWindow)
{
    ui->setupUi(this);

    connect(ui->btnBackRegisterWindow, &QPushButton::clicked, this, [this]()
    {
        MainWindow *mainWin = new MainWindow();
        mainWin->show();
        this->hide();
    });
}

registerWindow::~registerWindow()
{
    delete ui;
}
