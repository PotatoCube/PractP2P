#include <QApplication>
#include "p2pwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    P2PWindow window;
    window.show();
    return app.exec();
}
