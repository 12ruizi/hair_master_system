#ifndef MYSQL_H
#define MYSQL_H
//连接数据库，（创建连接）
// 创建一个连接然后不销毁一直复用，用到mysql的事务 和回滚
#include <QObject>
#include <QSqlDatabase>

class mysql:public QObject
{
    Q_OBJECT
public:

    mysql &operator = (const mysql&other) = delete;
    static mysql*get_mysql_db()
    {
        static mysql *instance = new mysql();
        return instance;
    }
    ~mysql();
    void mysql_init();//读取json初始化连接
    bool Is_connection();
    void mysql_close();
    void beginTransaction();
    void commitTransaction();
    void rollbackTransaction();
    QSqlDatabase get_db();
    //mysql执行语句
    QSqlQuery execute(QString createsql);
    bool execute_bool(QString createsql);


    //业务函数
    // void new_user();
    // void card_acc(int number);
    // void card_dec(int number);
    // void vip_card_acc(int number,int money);
    // void vio_card_dec(int number,int money);
signals:
void now_count_changed_signal(int Now_Numbers);
public slots:
   // void cord_acc();
   //  void parking_dec();
private:
 explicit mysql(QObject*parent = nullptr);//初始化连接数据库
private:
     QSqlDatabase _db;

};

#endif // MYSQL_H
