#include "mainwindow.h"
#include <QApplication>
//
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

       //TestInfo2NoWnd();

       QMessageBox msg;

       //QString msgtxt="success :) ";

       msg.setText("success :) ");

       msg.show();

       //

    return a.exec();
}
