#include "operationconfirmationwindow.h"
#include "ui_operationconfirmationwindow.h"
#include <QEvent>
#include "menuwindow.h"
#include <QJsonDocument>
#include <QJsonObject>

operationConfirmationWindow::operationConfirmationWindow(const QString &token, const QString &operationType, const QString &amount, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::operationConfirmationWindow)
{
    ui->setupUi(this);
    m_token = token;
    m_operationType = operationType;
    m_amount = amount;

    ui->infoLabel->setText(operationType + ": " + amount + " €");
    ui->progressBar->setMaximum(5);
    ui->progressBar->setValue(5);
    ui->progressBar->setTextVisible(false);
    ui->countdownLabel->setText("Returning to menu in 5 seconds...");

    this->setStyleSheet(R"(
        QWidget { background-color: #0f172a; }
        QLabel#checkLabel {
            color: #f1f5f9;
            font-size: 22px;
            font-weight: 500;
        }
        QLabel#infoLabel {
            color: #94a3b8;
            font-size: 16px;
        }
        QLabel#countdownLabel {
            color: #475569;
            font-size: 13px;
        }
        QLabel#iconLabel {
            color: #22c55e;
            font-size: 48px;
        }
            QProgressBar {
            background-color: #1e293b;
            border: none;
            border-radius: 4px;
            max-height: 6px;
        }
        QProgressBar::chunk { background-color: #22c55e; border-radius: 4px; }
    )");

    m_secondsLeft = 5;
    m_countdownTimer = new QTimer(this);
    connect(m_countdownTimer, &QTimer::timeout, this, [this]()
            {
                m_secondsLeft--;
                ui->countdownLabel->setText("Returning to menu in " + QString::number(m_secondsLeft) + " seconds...");
                ui->progressBar->setValue(m_secondsLeft);
                if (m_secondsLeft <= 0) m_countdownTimer->stop();
            });
    m_countdownTimer->start(1000);

    pQtimer = new QTimer(this);
    pQtimer->setSingleShot(true);
    pQtimer->setInterval(5000);
    connect(pQtimer, &QTimer::timeout, this, &operationConfirmationWindow::handleTimer);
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
