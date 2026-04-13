#include "customerservicewindow.h"
#include "ui_customerservicewindow.h"
#include "menuwindow.h"
#include "mainwindow.h"
#include <QEvent>

customerServiceWindow::customerServiceWindow(const QString &token, QWidget *parent) : QWidget(parent), ui(new Ui::customerServiceWindow), m_token(token)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);

    //timer
    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(30000);
    connect(pQtimer, &QTimer::timeout, this, &customerServiceWindow::handleTimer);

    this->installEventFilter(this);
    resetTimer();

}

customerServiceWindow::~customerServiceWindow()
{
    delete ui;
}

void customerServiceWindow::on_backserviceButton_clicked()
{
    pQtimer->stop();

    menuwindow *menuWin = new menuwindow(m_token);
    QJsonObject payloadObj;
    apiClient->decodeJwtToken(m_token, payloadObj);

    if (!payloadObj.isEmpty())
    {
        // Note: Since this is id_card, we convert it to string as expected by loadAccountInfo
        QString id_card_str = QString::number(payloadObj["id_card"].toInt());

        // 4. Load the data using id_card
        menuWin->loadAccountInfo(id_card_str);
    }

    menuWin->show();
    this->close();
}

void customerServiceWindow::resetTimer(){

    if(pQtimer->isActive()){
        pQtimer->stop();
    }
    pQtimer->start();
}

void customerServiceWindow::handleTimer(){
    pQtimer->stop();
    emit sendTimeOut();
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->hide();
}

bool customerServiceWindow::eventFilter(QObject *obj, QEvent *event){
    if(event->type()==QEvent::MouseButtonPress ||
        event->type()==QEvent::KeyPress ||
        event->type()==QEvent::TouchBegin ||
        event->type()==QEvent::Wheel)
    {
        resetTimer();
    }
    return QWidget::eventFilter(obj,event);
}


