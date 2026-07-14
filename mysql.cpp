#include "mysql.h"
#include <QApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
mysql::mysql(QObject*parent):QObject(parent) {

    mysql_init();
}

mysql::~mysql(){
    mysql_close();
};
void mysql::mysql_init()
{
    qDebug()<<"初始化mysql连接____mysql.cpp";
    //使用初始化后的数据
    QString filePath = QApplication::applicationDirPath()+"/init.json";
    QFile file(filePath);
    if(file.open(QIODevice::ReadOnly |QIODevice::Text))
    {
        QSqlDatabase::removeDatabase("qt_sql_default_connection");
        QByteArray jsonData = file.readAll();
        QJsonDocument jsonDoc(QJsonDocument::fromJson(jsonData));
        QJsonObject jsonObj = jsonDoc.object();
        QString ip = jsonObj["ip"].toString();
        QString user = jsonObj["account"].toString();
        QString password = jsonObj["password"].toString();
        QString DatabaseName = jsonObj["database"].toString();

        int port = jsonObj["port"].toInt();
        if(!QSqlDatabase::contains("qt_sql_default_connection"))
        {
            _db = QSqlDatabase::addDatabase("QMYSQL");
            _db.setHostName(ip);  //连接本地主机
            _db.setPort(port);
            _db.setDatabaseName(DatabaseName);
            _db.setUserName(user);
            _db.setPassword(password);
            bool ok = _db.open();
            if (!ok)
            {
                qDebug()<<"mysql open error_____mysql.cpp";
                //QMessageBox::information(this, "infor", "link success");
            qDebug() << "错误原因:" << _db.lastError().text(); // 这行最重要！
            }
            else
            {
                qDebug()<<"mysql connect successful______mysql.cpp";
            }
        }


    }


}
bool mysql::Is_connection(){
    if(_db.open())
    {
        return true;
    }
    else
    {
        return false;
    }

}
void mysql::mysql_close(){

    if(QSqlDatabase::contains("qt_sql_default_connection"))
    {
        _db.close();
    }
}
void mysql::beginTransaction(){
    _db.transaction();
}
void mysql::commitTransaction(){
    _db.commit();
}
void mysql::rollbackTransaction(){
    _db.rollback();
}
QSqlDatabase mysql::get_db(){
    return _db;
}
//sql 执行函数

QSqlQuery mysql::execute(QString createsql)
{
    //创建执行语句对象
    QSqlQuery query;
    if(!query.exec(createsql))
    {
        qDebug()<<"MySQL Execute error";

    }
    else
    {
        qDebug()<<"MySQL Execute success";

    }
    return query;
}
bool mysql::execute_bool(QString createsql)
{
    //创建执行语句对象
    QSqlQuery query;
    if(!query.exec(createsql))
    {
        qDebug()<<"MySQL Execute error";
        return false;
    }
    else
    {
        qDebug()<<"MySQL Execute success";
        return true;
    }

}




//业务函数 减发卡的次数减1，新的用户添加，旧的用户重新冲卡（直接复用旧数据 剩余次数+10）
         //会员卡 会员卡充值  会员卡

// void mysql::new_user();
// void mysql::card_acc(int number){}
// void mysql::card_dec(int number){}
// void mysql::vip_card_acc(int number,int money){};
// void mysql::vio_card_dec(int number,int money){};






