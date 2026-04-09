#include "customerservicewindow.h"
#include "ui_customerservicewindow.h"
#include "menuwindow.h"

customerServiceWindow::customerServiceWindow(const QString &token, QWidget *parent) : QWidget(parent), ui(new Ui::customerServiceWindow), m_token(token)
{
    ui->setupUi(this);
    apiClient = new ApiClient(this);
}

customerServiceWindow::~customerServiceWindow()
{
    delete ui;
}

void customerServiceWindow::on_backserviceButton_clicked()
{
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

