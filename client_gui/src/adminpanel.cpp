#include "adminpanel.h"
#include "ui_adminpanel.h"

#include <QDebug>
#include <QMessageBox>

AdminPanel::AdminPanel(QWidget* parent) : QWidget(parent), ui(new Ui::AdminPanel) {
    ui->setupUi(this);
}

AdminPanel::~AdminPanel() {
    qDebug() << "Admin panel destructor";
    delete ui;
}

void AdminPanel::on_btnPushMessage_clicked()
{
    QString message = ui->txtMessage->toPlainText().trimmed();

    if (message.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Сообщение не может быть пустым!");
        return;
    }

    emit pushMessage(message);

    ui->txtMessage->clear();
}

