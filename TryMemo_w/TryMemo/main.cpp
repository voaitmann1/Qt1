#include "mainwindow.h"
#include <QApplication>
#include"tests.h"
#include<QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    //
    TestInfo(&w);
    //writeln(&w.logger,"success");
    TestInfo2NoWnd();
    writeln(&w.logger,"success");
    /*QMessageBox msg;
    msg.setText("success :) ");
    msg.show();*/

    //
    return a.exec();
}
