#include "mainwindow.h"
#include "ui_mainwindow.h"
#include"mylib.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //
    this->logger.ConsoleInterface=false;
    this->logger.debugConsole=true;
    this->logger.qListView=ui->listView;
    this->logger.qPlainTextEdit=ui->plainTextEdit;
    this->logger.qTextBrowser=ui->textBrowser;
    //this->logger.qslModel=new QStringListModel(this);
    //
    //ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

//void MainWindow::TestInfo(){
//    TValsShowHide vsh;
//    QString s, sn;
//    vsh.FullFileName="C:\\temp\\CppProtocol.txt";
//    vsh.ConsoleInterface=false;
//    vsh.debugConsole=true;
//    vsh.f=fopen("C:\\temp\\qf1.txt", "w");
//    //vsh.qListView=ui.listView;
//    //vsh.qPlainTextEdit=ui.plainTextEdit;
//    //vsh.qTextBrowser=ui.textBrowser;
//    vsh.qListView=ui->listView;
//    vsh.qPlainTextEdit=ui->plainTextEdit;
//    vsh.qTextBrowser=ui->textBrowser;
//    int SomeParam=8, curParam;
//    for(curParam; curParam<=10; curParam++){
//        if(curParam==SomeParam){
//            break;
//        }
//        sn.setNum(curParam);
//        s=sn;
//        writeln(&vsh, s);
//    }
//}

