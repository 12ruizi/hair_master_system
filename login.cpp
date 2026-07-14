#include "login.h"
#include "ui_login.h"
#include "mainwindow.h"

login::login(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::login)
{
    ui->setupUi(this);
}

login::~login()
{
    delete ui;
}

void login::on_pushButton_clicked()
{

    MainWindow* _mainWindow = new MainWindow();
    _mainWindow->show();
    this->close();

}

