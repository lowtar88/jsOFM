#include <QApplication>
#include "jsOFM.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    jsOFM mainWindow;
    mainWindow.show();


    return app.exec();
}


