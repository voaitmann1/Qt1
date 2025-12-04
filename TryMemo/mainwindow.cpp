#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //
    this->logger.qListView=ui->listView;
    this->logger.qPlainTextEdit=ui->plainTextEdit;
    this->logger.qTextBrowser=ui->textBrowser;

    //
}

MainWindow::~MainWindow()
{
    delete ui;
}
