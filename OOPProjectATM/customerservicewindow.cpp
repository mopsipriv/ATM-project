#include "customerservicewindow.h"
#include "ui_customerservicewindow.h"
#include "menuwindow.h"
#include "mainwindow.h"
#include <QEvent>

customerServiceWindow::customerServiceWindow(const QString &token, QWidget *parent) : QWidget(parent), ui(new Ui::customerServiceWindow), m_token(token)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
        background: transparent;
        font-size: 14px;
    }
    QFrame#phoneFrame, QFrame#emailFrame, QFrame#chatFrame {
        background-color: #1e293b;
        border: 1px solid #334155;
        border-radius: 10px;
    }
    QLabel#phoneLabel, QLabel#emailLabel, QLabel#chatLabel {
        color: #64748b;
        font-size: 11px;
    }
    QLabel#numberLabel, QLabel#addressLabel, QLabel#chat247Label {
        color: #f1f5f9;
        font-size: 16px;
    }
    QLabel#onlineLabel {
        color: #22c55e;
        font-size: 14px;
    }
    QLabel#needhelpLabel {
        color: #64748b;
        font-size: 11px;
    }
    QLabel#customerLabel {
        color: #f1f5f9;
        font-size: 22px;
        font-weight: 500;
    }
    QPushButton#backserviceButton {
        background-color: transparent;
        color: #94a3b8;
        border: 1px solid #334155;
        border-radius: 8px;
        padding: 10px;
        font-size: 13px;
    }
    QPushButton#backserviceButton:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
    }
)");
    /*
     *     QPushButton#backserviceButton:hover {
        border-color: #94a3b8;
        color: #f1f5f9;
        background-color: #1e293b;*/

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


