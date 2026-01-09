#include "mainwindow.h"

#include <QDebug>
#include <QMessageBox>
#include <QRandomGenerator>

#include "auth.h"
#include "client_lib.h"
#include "client_lib_stub.h"  // Заглушка
#include "ui_mainwindow.h"
#include "user_manager.h"

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    init();
}

MainWindow::MainWindow(std::shared_ptr<client_lib::ClientApp> client, const user_manager::User user, QWidget* parent) :
    QMainWindow(parent), ui(new Ui::MainWindow), client_(client), user_(user) {
    ui->setupUi(this);

    init();
}

MainWindow::~MainWindow() {
    qDebug() << "MainWindow destructor";

    stopPushNotifications();

    delete ui;
}

void MainWindow::init() {
    if (!client_) {
        QMessageBox::critical(this, "Initialization Error", "Client is not initialized");
        throw std::runtime_error("Client is not initialized");
    }

    ui->lblUsername->setText(user_.username);
    QString clientTypeInfo = user_manager::GetClietTypeStr(user_.clientType);
    ui->lblClientType->setText(clientTypeInfo);

    if (user_.clientType == client_lib::ClientType::Admin) {
        setupAdminPanel();
    }

    // TODO Заглушка
    startPushNotifications();
}

void MainWindow::setupAdminPanel() {
    adminPanel = new AdminPanel();
    adminPanel->setAttribute(Qt::WA_DeleteOnClose);
    adminPanel->layout()->setContentsMargins(0, 0, 0, 10);

    ui->VL_MainView->insertWidget(1, adminPanel);

    connect(adminPanel, &AdminPanel::pushMessage, this, &MainWindow::onPushMessage);
}

void MainWindow::on_btnLogOut_clicked() {
    LogOut();
}

void MainWindow::on_btnExit_clicked() {
    QApplication::quit();
}

void MainWindow::LogOut() {
    Auth* authWindow = new Auth(user_.username);
    authWindow->setAttribute(Qt::WA_DeleteOnClose);
    authWindow->show();

    this->close();
}

void MainWindow::on_btnConnect_clicked() {
    connectToServer();
}

void MainWindow::on_btnDisconnect_clicked() {
    disconnect();
}

void MainWindow::connectToServer() {
    // TODO Проверить, что сервер включен

    if (ui->leServerAddress->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка заполнения", "Не ввели Ip-адрес сервера!");
        return;
    }

    // TODO
    client_lib::connect(ui->leServerAddress->text().toStdString(), ui->leServerPort->text().toInt());
}

void MainWindow::disconnectFromServer() {
    // TODO заглушка
    client_lib::disconnect();
}

void MainWindow::onPushMessage(const QString& message) {
    pushMessage(message);
}

void MainWindow::pushMessage(const QString& message) {
    if (message.isEmpty()) {
        QMessageBox::warning(this, tr("Ошибка"), tr("Сообщение не может быть пустым"));
        return;
    }

    qDebug() << "Push message requested from admin panel:" << message;

    // TODO
    // client_->getCurrentUser()->sendPush(message.toStdString());

    ui->listMessageWidget->addItem(message);
}

void MainWindow::startPushNotifications() {
    if (!notifyPushTimer_) {
        notifyPushTimer_ = std::make_unique<QTimer>(this);
        connect(notifyPushTimer_.get(), &QTimer::timeout, this, &MainWindow::onPushNotification);
    }

    notifyPushTimer_->start(5000);

    qDebug() << "Заглушка пуш-уведомлений запущена (интервал: 5 сек)";
}

void MainWindow::stopPushNotifications() {
    if (notifyPushTimer_ && notifyPushTimer_->isActive()) {
        notifyPushTimer_->stop();
        qDebug() << "Заглушка пуш-уведомлений остановлена";
    }
}

void MainWindow::onPushNotification() {
    notifyCounter_++;

    // Список возможных уведомлений
    QStringList messages = {"Новое сообщение в чате",
                            "Обновление системы доступно",
                            "Новый пользователь онлайн",
                            "Встреча запланирована на 15:00",
                            "Проверьте вашу почту",
                            "Система обновлена до версии 2.1",
                            "Резервное копирование завершено",
                            "Напоминание: совещание через 10 минут",
                            "Получен новый файл",
                            "Температура сервера в норме",
                            "Обновление базы данных",
                            "Новое уведомление от системы",
                            "Пользователь Admin вошел в систему",
                            "Завершена синхронизация данных",
                            "Проверка безопасности пройдена"};

    int index = QRandomGenerator::global()->bounded(messages.size());
    QString message = messages[index];

    ui->listMessageWidget->addItem(message);

    // Логируем
    qDebug() << "Пуш-уведомление:" << message;
}
