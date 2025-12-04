#include "tests.h"
#include"mainwindow.h"

//Tests::Tests()
//{

//}

void TestInfo(MainWindow* w){
    QString s, sn;
    w->logger.FullFileName="C:\\temp\\CppProtocol.txt";
    w->logger.ConsoleInterface=false;
    w->logger.debugConsole=true;
    w->logger.f=fopen("C:\\temp\\qf1.txt", "w");
    w->logger.ShowMessage=false;
    w->logger.ShowTextBrowser=true;
    w->logger.ShowPlainText=true;
    int SomeParam=8, curParam;
    for(curParam; curParam<=10; curParam++){
        if(curParam==SomeParam){
            break;
        }
        sn.setNum(curParam);
        s=sn;
        writeln(&w->logger, s);
    }
}

void TestInfo2NoWnd(){
    TValsShowHide logger;
    QString s, sn;
    logger.EnableWriting();
    logger.FullFileName="C:\\temp\\CppProtoco2.txt";
    logger.ConsoleInterface=false;
    logger.debugConsole=true;
    logger.ShowMessage=false;
    logger.ShowTextBrowser=false;
    logger.ShowPlainText=false;
    //logger.f=fopen("C:\\temp\\qf2.txt", "w");//works well
    FILE*f=fopen("C:\\temp\\qf3.txt", "w");
    logger.f=f;
    int SomeParam=8, curParam;
    writeln(&logger, "TestInfo2NoWnd starts working");
    for(curParam; curParam<=10; curParam++){
        if(curParam==SomeParam){
            break;
        }
        sn.setNum(curParam);
        s=sn;
        writeln(&logger, s);
    }
    fclose(logger.f);//so arb ma lines ud n'lif'd kin file
    writeln(&logger, "TestInfo2NoWnd finishes working");
    writeln(&logger, "success");
    //fclose(logger.f);//so arb gut et lif all
}

