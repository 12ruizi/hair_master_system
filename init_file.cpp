#include "init_file.h"
#include "ui_init_file.h"
#include "QJsonObject"
#include <QTextEdit>
#include "mysqlinit.h"
#include "login.h"
Init_file::Init_file(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Init_file)
{
    ui->setupUi(this);
}

Init_file::~Init_file()
{
    delete ui;
    delete _Init;
    delete _list;
}

//保存json完文件夹之后 ，初始化连接（看连接是否成功）
bool Init_file::File_MySQLInit()
{
    _mysql = mysql::get_mysql_db();//获得全局唯一实例
    if(_mysql->Is_connection())
    {
        qDebug()<<"数据库连接成功";

    }
    else {
        qDebug()<<"数据库未连接";
    }
    _Init = new mysqlInit;// 初始化数据库连接；
    //首次启动的表格，触发器初始化
    QTextEdit *editList  = new QTextEdit(this);
    //设置样式
    editList->setAlignment(Qt::AlignCenter);
    editList->setAlignment(Qt::AlignCenter);
    editList->setTextColor(Qt::yellow);
    editList->setTextBackgroundColor(Qt::transparent); //背景透明
    editList->show();
    editList->append("初始化ing");
    _Init->create_MemberAccounts_Table();
    editList->append("初始化会员信息表完成");
    _Init->create_Customers_Table();
    editList->append("初始化会员卡信息完成");
    _Init->create_Consume_Logs();
    editList->append("初始化会员消费信息完成");
    // _Init->create_curCard_view();
    // editList->append("初始化会员视图信息完成");
    editList->close();
    delete editList;
    return _mysql->execute_bool("select *from Customers");
}

void Init_file::save_json(Init_file::InitMySqlFileList*list)
{
    //设置Json对象，将所有的数据存储到本地
    QString filePath = QApplication::applicationDirPath()+"/init.json";
    QFile file(filePath);
    if(file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        qDebug()<<"创建json对象，保存文件";
        //创建JSON类
        QJsonObject jsonObj;
       //插入数据
        jsonObj.insert("ip",list->IP);
        jsonObj.insert("port",list->PORT);
        jsonObj.insert("database",list->database);
        jsonObj.insert("account",list->account);
        jsonObj.insert("password",list->password);

        //写入
        QJsonDocument jsonDoc(jsonObj);
        QString jsonString = jsonDoc.toJson(QJsonDocument::Indented);
        file.write(jsonString.toUtf8());
        qDebug()<<"数据库初始化文件保存本地";
        file.close();
       // 文件测试
        if(File_MySQLInit())
        {
            login*_login =new login;
            _login ->show();
            this->close();
        }
       else
        {
            qDebug()<<"数据库未连接";
            QMessageBox::information(this,"登录失败","请重新初始化信息，请检查");
            QFile::remove(filePath);
        }
    }

}


void Init_file::on_pushButton_clicked()
{
    qDebug()<<"数据库初始化";
    _list = new InitMySqlFileList;
    _list->IP = ui->IP_lineEdit->text();
    _list->PORT = ui->port_lineEdit_->text().toInt();
    _list->account = ui->account_lineEdit_->text();
    _list->password = ui->password_lineEdit_->text();
    _list->database = ui->database_lineEdit_->text();
    //将list的数据保存到JSON当中；
    qDebug()<<"保存json文件";
    save_json(_list);
    qDebug()<<"保存json文件完成";
}

