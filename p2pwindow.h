#ifndef P2PWINDOW_H
#define P2PWINDOW_H

#include <QMainWindow>
#include <QTcpServer>

class P2PWindow : public QMainWindow
{
public:
    P2PWindow(QWidget *parent = nullptr);
    ~P2PWindow();

private slots:
    void onStartServer();
    void onNewConnection();
    void onReadyRead();
    void onDisconnected();

private:
    QTcpServer *server;
    QList<QTcpSocket *> clients;
    QMap<QTcpSocket *, QString> pendingInvites;
    void setupUI();
    void showMessage(const QString &msg);
};

#endif