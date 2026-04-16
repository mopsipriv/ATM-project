#include "operationconfirmationwindow.h"
#include "ui_operationconfirmationwindow.h"
#include <QEvent>
#include "menuwindow.h"
#include <QJsonDocument>
#include <QJsonObject>

operationConfirmationWindow::operationConfirmationWindow(const QString &token,const QString &operationType, const QString &amount, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::operationConfirmationWindow)
{
    ui->setupUi(this);

    this->setStyleSheet(R"(
    Qnewoperationwindow {
        background-color: #0f172a;
    }
    QWidget {
        background-color: #0f172a;
    }
    QLabel {
        color: #f1f5f9;
)");

    m_token = token;
    m_operationType = operationType;
    m_amount=amount;
    ui->infoLabel->setText(operationType + ": " + amount + " €");

    pQtimer=new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(5000);
    connect(pQtimer,&QTimer::timeout,this, &operationConfirmationWindow::handleTimer);
    pQtimer->start();
}

void operationConfirmationWindow::handleTimer(){
    menuwindow *menuWin= new menuwindow(m_token);
    QStringList tokenParts = m_token.split('.');
    if (tokenParts.length() >= 2) {
        QByteArray payload = QByteArray::fromBase64(tokenParts[1].toUtf8(), QByteArray::Base64UrlEncoding);
        QJsonObject obj = QJsonDocument::fromJson(payload).object();
        QString id_card = QString::number(obj["id_card"].toInt());
        menuWin->loadAccountInfo(id_card);
    }
    menuWin->show();
    this->hide();
}

operationConfirmationWindow::~operationConfirmationWindow()
{
    delete ui;
}
