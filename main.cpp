#include <QApplication>

#include <QSqlDatabase>
#include <QDebug>
#include <QSqlError>
#include "init_file.h"
#include "mainwindow.h"
// #include "mysql.h"
int main(int argc, char *argv[])
{

    QApplication a(argc, argv);
    QString filePath = QApplication::applicationDirPath()+"/init.json";
    QFile file(filePath);
    if(!file.open(QIODevice::ReadOnly |QIODevice::Text))
    {

        qDebug()<<"文件不存在，初始化！";
        Init_file *initmysql_file =new Init_file;
        initmysql_file ->show();
        file.close();

    }


    else
    {

        //文件存在启动主程序
        MainWindow * _login =new MainWindow;
        _login ->show();
        file.close();
   }

    return QApplication::exec();
}
