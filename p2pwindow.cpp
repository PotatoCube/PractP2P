#include "p2pwindow.h"

#include <QLineEdit>
#include <QTcpSocket>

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
        //showMessage("Сервер уже запущен на порту " + QString::number(server->serverPort()));
        return;
    }

    quint16 port = findChild<QLineEdit *>("portInput")->text().toUShort();
    if (port == 0)
        port = 12345;

    if (server->listen(QHostAddress::Any, port))
    {
        //showMessage("Сервер запущен на порту " + QString::number(port));
        //showMessage("Ваш IP: " + QHostAddress(QHostAddress::LocalHost).toString());
    }
    else
    {
        //showMessage("Ошибка запуска сервера: " + server->errorString());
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

        //showMessage("Новое подключение от " + client->peerAddress().toString());
    }
}

void P2PWindow::onReadyRead()
{
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket)
        return;

    QString data = QString::fromUtf8(socket->readAll());
    //showMessage("Получено: " + data);

    if (data.startsWith("INVITE:"))
    {
        QString senderName = data.mid(7);
        pendingInvites[socket] = senderName;
        findChild<QLineEdit *>("inviteInfo")->setText("Приглашение от " + senderName);
        //showMessage("Получено приглашение от " + senderName);
    }
    else if (data.startsWith("ACCEPT:"))
    {
        //showMessage("Приглашение принято!");
        // Здесь можно начать обмен данными
    }
    else if (data.startsWith("REJECT:"))
    {
        //showMessage("Приглашение отклонено");
        socket->close();
    }
    else
    {
        //showMessage("Сообщение: " + data);
    }
}

void P2PWindow::onDisconnected()
{
    //showMessage("Соединение разорвано");
}
