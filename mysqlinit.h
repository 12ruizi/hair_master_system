#ifndef MYSQLINIT_H
#define MYSQLINIT_H
//初始化数据库

#include  <QDebug>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QJsonDocument>
#include <QMessageBox>
#include <QFile>
#include <QApplication>
#include <QJsonObject>
#include <QObject>
#include <QResource>
#include "mysql.h"
//执行Mysql初始化语句
/*初始化表格
 * 初始化数据库表关系
 * 初始化数据库数据
 * 初始化触发器
 */
enum class CardType : int {
    HaircutCard = 1,  // 剪发次卡
    VIPStoredCard = 2, // 储值会员卡
    PermCard = 3,     // 烫染套餐卡
    WashCard = 4      // 洗护卡
};
class mysqlInit:public QObject
{
public:
  explicit mysqlInit(QObject*parent = nullptr);
  ~mysqlInit();
  void create_Customers_Table();
  void create_MemberAccounts_Table();
  void create_Consume_Logs();
  void Init();
 void create_curCard_view();



  private:
  mysql*_mysql;

};

#endif // MYSQLINIT_H
