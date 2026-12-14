#include <QApplication>
#include <QFont>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setFont(QFont(QStringLiteral("Bahnschrift Condensed"), 10));
    MainWindow window;
    window.showMaximized();
    return app.exec();
}
