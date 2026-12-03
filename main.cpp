#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    // Создаем приложение (цикл событий, без которого не работает отрисовка и мышь)
    QApplication a(argc, argv);

    // Создаем главное окно
    MainWindow w;
    w.show();

    // Запускаем цикл событий
    return a.exec();
}