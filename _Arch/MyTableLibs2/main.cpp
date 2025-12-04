#include <QCoreApplication>

#include"mylib.h"
#include"tests.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    printf("Hello, world!\n");

    Test1DLib();
    /*
    Test2DLib();//error

    //TestArr2DResizeAndTransposeV1();
    TestArr2DResizeAndTransposeV1_1();
    TestArr2DResizeAndTransposeV2AndSeek();
    */
    //
    Test2DVectLib2();
    TestArr2DResizeAndTransposeV2AndSeek();
    TestKynemParams();

    printf("\nTesting mathematics...\n");

    TestMath();

    TestMiscel();

    printf("\nAll functions successfully tested.\n");

    return a.exec();
}
