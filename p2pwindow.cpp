#include "p2pwindow.h"

#include <QLineEdit>
#include <QTcpSocket>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

P2PWindow::P2PWindow(QWidget *parent)
    : QMainWindow(parent), server(nullptr)
{
    setupUI();
}

P2PWindow::~P2PWindow()
{
    if (server)
    {
        server->close();
        delete server;
    }
}

void P2PWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    setWindowTitle("P2P Network Client");
    resize(450, 400);

    QLabel *portLabel = new QLabel("Порт сервера:", this);
    
    QLineEdit *portInput = new QLineEdit(this);
    portInput->setObjectName("portInput");
    portInput->setPlaceholderText("12345");

    QPushButton *startServerBtn = new QPushButton("Запустить сервер", this);

    QLabel *inviteLabel = new QLabel("Входящий инвайт:", this);
    
    QLineEdit *inviteInfo = new QLineEdit(this);
    inviteInfo->setObjectName("inviteInfo");
    inviteInfo->setReadOnly(true);
    inviteInfo->setPlaceholderText("Нет активных приглашений");

    QLabel *logLabel = new QLabel("Лог событий:", this);
    QTextEdit *logOutput = new QTextEdit(this);
    logOutput->setObjectName("logOutput"); 
    logOutput->setReadOnly(true);

    QHBoxLayout *serverLayout = new QHBoxLayout();
    serverLayout->addWidget(portLabel);
    serverLayout->addWidget(portInput);
    serverLayout->addWidget(startServerBtn);

    QHBoxLayout *inviteLayout = new QHBoxLayout();
    inviteLayout->addWidget(inviteLabel);
    inviteLayout->addWidget(inviteInfo);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->addLayout(serverLayout);
    mainLayout->addLayout(inviteLayout);
    mainLayout->addWidget(logLabel);
    mainLayout->addWidget(logOutput);

    connect(startServerBtn, &QPushButton::clicked, this, &P2PWindow::onStartServer);
}

void P2PWindow::showMessage(const QString &msg)
{
    QTextEdit *logOutput = findChild<QTextEdit *>("logOutput");
    if (logOutput)
    {
        logOutput->append(msg);
    }
}


void P2PWindow::onStartServer()
{
    if (!server)
    {
        server = new QTcpServer(this);
        connect(server, &QTcpServer::newConnection, this, &P2PWindow::onNewConnection);
    }

    if (server->isListening())
    {
        showMessage("Сервер уже запущен на порту " + QString::number(server->serverPort()));
        return;
    }

    quint16 port = findChild<QLineEdit *>("portInput")->text().toUShort();
    if (port == 0)
        port = 12345;

    if (server->listen(QHostAddress::Any, port))
    {
        showMessage("Сервер запущен на порту " + QString::number(port));
        showMessage("Ваш IP: " + QHostAddress(QHostAddress::LocalHost).toString());
    }
    else
    {
        showMessage("Ошибка запуска сервера: " + server->errorString());
    }
}

void P2PWindow::onNewConnection()
{
    while (server->hasPendingConnections())
    {
        QTcpSocket *client = server->nextPendingConnection();
        clients.append(client);

        connect(client, &QTcpSocket::readyRead, this, &P2PWindow::onReadyRead);
        connect(client, &QTcpSocket::disconnected, this, &P2PWindow::onDisconnected);

        showMessage("Новое подключение от " + client->peerAddress().toString());
    }
}

void P2PWindow::onReadyRead()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket)
        return;

    QString data = QString::fromUtf8(socket->readAll());
    showMessage("Получено: " + data);

    if (data.startsWith("INVITE:"))
    {
        QString senderName = data.mid(7);
        pendingInvites[socket] = senderName;
        findChild<QLineEdit *>("inviteInfo")->setText("Приглашение от " + senderName);
        showMessage("Получено приглашение от " + senderName);
    }
    else if (data.startsWith("ACCEPT:"))
    {
        showMessage("Приглашение принято!");
        // Здесь можно начать обмен данными
    }
    else if (data.startsWith("REJECT:"))
    {
        showMessage("Приглашение отклонено");
        socket->close();
    }
    else
    {
        showMessage("Сообщение: " + data);
    }
}

void P2PWindow::onDisconnected()
{
    showMessage("Соединение разорвано");
}
