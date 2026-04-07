#include "menuwindow.h"
#include "ui_menuwindow.h"
#include <QMessageBox>
#include "transactionshistorywindow.h"

menuwindow::menuwindow(const QString &token, QWidget *parent) : QDialog(parent), ui(new Ui::menuwindow), m_token(token)
{
    ui->setupUi(this);

    apiClient = new ApiClient(this);
    apiClient->setToken(m_token);

    // Kytketään signaalit slotteihin
    connect(apiClient, &ApiClient::accountInfoReceived, this, &menuwindow::handleAccountInfoReceived);
    connect(apiClient, &ApiClient::accountInfoFailed, this, &menuwindow::handleAccountInfoFailed);
    connect(ui->operationButton, &QPushButton::clicked, this, &menuwindow::on_operationButton_clicked);
}

menuwindow::~menuwindow()
{
    delete ui;
}

void menuwindow::loadAccountInfo(const QString &id_card)
{
    apiClient->getAccountInfo(id_card);
}

void menuwindow::handleAccountInfoReceived(const QJsonArray &info)
{
    // Nollataan labelit ensin
    ui->debitbalancelabel->setText("Debit: -");
    ui->creditbalancelabel->setText("Credit: -");
    ui->debitcardlabel->setText("");
    ui->creditcardlabel->setText("");

    for (const QJsonValue &val : info)
    {
        QJsonObject account = val.toObject();

        QString type        = account["account_type"].toString();
        QString balance     = account["balance"].toString();
        QString creditLimit = account["credit_limit"].toString();
        int     id_account  = account["id_account"].toInt();
        int     id_card     = account["id_card"].toInt();

        if (type == "debit")
        {
            ui->debitbalancelabel->setText("Debit xxxx: " + balance + " $");
            ui->debitcardlabel->setText("Card ID: " + QString::number(id_card));
            m_id_account = id_account; // tallennetaan myöhempää käyttöä varten
        }
        else if (type == "credit")
        {
            ui->creditbalancelabel->setText("Credit xxxx: " + creditLimit + " $");
            ui->creditcardlabel->setText("Card ID: " + QString::number(id_card));
        }
    }
}

void menuwindow::handleAccountInfoFailed(const QString &error)
{
    QMessageBox::critical(this, "Virhe", "Tilin tietojen haku epäonnistui:\n" + error);
    qDebug() << "accountInfoFailed! Error:" << error;
}

// --- Napit ---

void menuwindow::on_balanceButton_clicked()
{
    // Voit lisätä tähän refresh-logiikan jos tarvitaan
}

void menuwindow::on_historyButton_clicked()
{
    transactionsHistoryWindow *historyWin = new transactionsHistoryWindow(m_token, m_id_account);
    historyWin->show();
    this->hide();
}

void menuwindow::on_customerButton_clicked()
{
    // TODO
}

void menuwindow::on_profileButton_clicked()
{
    // TODO
}

void menuwindow::on_operationButton_clicked()
{

}

void menuwindow::on_exitButton_clicked()
{
    this->close();
}