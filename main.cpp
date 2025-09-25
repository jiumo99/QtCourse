#include "qwmainwind.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("文本编辑器");
    QWMainWind w;
    w.show();

    return a.exec();
}
