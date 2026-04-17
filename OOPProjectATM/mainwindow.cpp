#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "loginwindow.h"
#include "registerwindow.h"

MainWindow::MainWindow(QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //style
    this->setStyleSheet(R"(
    QMainWindow {
        background-color: #0f172a;
    }
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
    }
    QPushButton#btnLogin {
        background-color: #3b82f6;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
    QPushButton#btnLogin:hover {
        background-color: #2563eb;
    }
    QPushButton#btnRegister {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 14px;
        font-size: 15px;
    }
    QPushButton#btnRegister:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }

)");

    // When Login button is pressed, open LoginWindow
    connect(ui->btnLogin, &QPushButton::clicked, this, [this]()
    {
        LoginWindow *loginWin = new LoginWindow();
        loginWin->show();
        this->hide();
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