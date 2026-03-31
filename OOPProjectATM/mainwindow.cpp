#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "loginwindow.h"
#include "registerwindow.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // When Login button is pressed, open LoginWindow
    connect(ui->btnLogin, &QPushButton::clicked, this, [this]()
    {
        LoginWindow *loginWin = new LoginWindow();
        loginWin->show();
        this->hide(); // hide welcome screen
    });

    connect(ui->btnRegister, &QPushButton::clicked, this, [this]()
    {
        registerWindow *registerWin = new registerWindow();
        registerWin->show();
        this->hide();
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}