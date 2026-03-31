#include "cardsinformationwindow.h"
#include "ui_cardsinformationwindow.h"

cardsInformationWindow::cardsInformationWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::cardsInformationWindow)
{
    ui->setupUi(this);
}

cardsInformationWindow::~cardsInformationWindow()
{
    delete ui;
}
