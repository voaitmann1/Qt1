#include <QCoreApplication>

#include"tests1.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    //
    //TestRungeSimple();
    //TestPolynomialEqsPowerFrom2To4();
    TestPolynomialEqsPowerFrom2To4_AsClass();
    //TestComplexNum();
    //
    return a.exec();
}
