#include "memberservice.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>
#include <QDateTime>
#include "mysql.h"
MemberService::MemberService(QObject *parent) : QObject(parent) {}
//会员表行转换列
QList<CustomerRow> MemberService::rowList()
{
    QList<CustomerRow> res;
    QMap<int, CustomerRow> tempMap;
    QSqlQuery query;
    // 查询原始一对多明细
    query.exec(R"(
        SELECT c.customer_id,c.name,c.phone,a.card_type,a.value,a.lastConsume_date
        FROM customers c LEFT JOIN member_accounts a ON c.customer_id = a.customer_id
    )");

    while (query.next())
    {
        int cid = query.value("customer_id").toInt();
        CustomerRow &row = tempMap[cid];
        if (row.id == 0)
        {
            row.id = cid;
            row.name = query.value("name").toString();
            row.phone = query.value("phone").toString();
        }

        int type = query.value("card_type").toInt();
        double val = query.value("value").toDouble();
        QString date = query.value("lastConsume_date").toString();
        if (type == 1) row.cutCount += val;
        if (type == 2) row.balance += val;
        if (!date.isEmpty()) {
            row.lastDate = QDateTime::fromString(date, Qt::ISODate);
        }
    }
    return tempMap.values();
}
//根据会员id找到账户id
int MemberService:: find_account_id(int customer_id,int _card_type)
{
    int aid =-1;
    mysql * dbManager  = mysql::get_mysql_db();
    // 安全检查
    if (!dbManager || !dbManager->Is_connection()) {
        qDebug() << "数据库未连接";
        return false;
    }

    try {
        QSqlQuery query(dbManager->get_db());
        query.prepare("SELECT account_id FROM member_accounts WHERE customer_id=:c_id AND card_type=:c_type");
        query.bindValue(":c_id",customer_id);
        query.bindValue(":c_type",_card_type);
        if (!query.exec())
        {
            throw query.lastError();
        }

        if (query.next())
        {
            aid = query.value("account_id").toInt();
            return aid;
        }
        else
        {
            qDebug() << "没有找到类型为：" << _card_type << " 的客户ID：" << customer_id<<"___________memberservice";
            return -1; // 没查到数据，返回 -1
        }
    } catch (const QSqlError &e) {
        qDebug() << "Find account_id Error:" << e.text();
        return -1;
    }

}
// 新增会员
bool MemberService::addNewMember(const QString &name, const QString &phone, int cardType,int number) {
    mysql * dbManager  = mysql::get_mysql_db();
    // 安全检查
    if (!dbManager || !dbManager->Is_connection()) {
        qDebug() << "数据库未连接";
        return false;
    }
    dbManager->beginTransaction();
    try {
        QSqlQuery query(dbManager->get_db());
        int newCid = -1;
        query.prepare("INSERT INTO customers (name, phone) VALUES (:name, :phone)");
        query.bindValue(":name", name);
        query.bindValue(":phone", phone);
        if (!query.exec()) {throw query.lastError();}
        newCid = query.lastInsertId().toInt(); // 获取新生成的 customer_id
        // 2. 初始化账户表
        create_account(newCid,cardType,number);
        dbManager->commitTransaction(); // 提交事务
        return true;
    } catch (const QSqlError &e) {
        dbManager->rollbackTransaction(); // 出错回滚
        qDebug() << "Add Member Error:" << e.text();
        return false;
    }
}

// 处理交易（充值或消费）
bool MemberService::processTransaction(int customer_id,int accountId, int card_type,int consume_type, double amount, const QString &remark) {
    if (accountId <= 0) {
        qDebug() << "错误：无效的账户ID";
        return false;
    }
    mysql * dbManager  = mysql::get_mysql_db();
    // 安全检查
    if (!dbManager || !dbManager->Is_connection()) {
        qDebug() << "数据库未连接";
        return false;
    }
    dbManager->beginTransaction();
    try {
        QSqlQuery query(dbManager->get_db());
        query.prepare("UPDATE member_accounts SET value = value + :amt, lastConsume_date = NOW() WHERE account_id = :aid AND (value + :amt) >= 0");
        query.bindValue(":amt", amount);
        query.bindValue(":aid", accountId);
        if (!query.exec()){

            throw query.lastError();
        }
            if (query.numRowsAffected() == 0) {
            throw QSqlError("", "余额不足或账户不存在", QSqlError::StatementError);
        }
        // 3. 写入消费日志表
        write_consume_log(customer_id,card_type,consume_type,amount,remark);
        dbManager->commitTransaction();
        return true;
    }
    catch (const QSqlError &e) {
        dbManager->rollbackTransaction();
        qDebug() << " 消费或充值Error:" << e.text();
        return false;
    }
}
//查余额
double MemberService::getAccountBalance(int accountId) {
    QSqlQuery query;
    query.prepare("SELECT value FROM member_accounts WHERE account_id = :id");
    query.bindValue(":id", accountId);

    // 2. 执行并获取结果
    if (query.exec() && query.next()) {
        return query.value("value").toDouble(); // 把数据库里的数字拿回来
    }
    return 0.0; // 没查到就返回 0
}
//写入消费日志
bool MemberService::write_consume_log(int coustomer_id,int card_type,int consume_type,double amount,QString remark)
{
    try{
        QSqlQuery query;
        query.prepare("INSERT INTO consume_logs (customer_id, consume_type, consume_amount, remark, card_type) "
                      "VALUES (:cid, :type, :amt, :rem, :ct)");
        query.bindValue(":cid",  coustomer_id);
        query.bindValue(":type", consume_type);
        query.bindValue(":amt", amount);
        query.bindValue(":rem", remark);
        query.bindValue(":ct", card_type);
        if (!query.exec()) throw query.lastError();
        return true;
    } catch (const QSqlError &e) {
        qDebug() << "Transaction Error:" << e.text();
        return false;
    }
}


//创建账户
bool MemberService::create_account(int coustomer_id,int card_type,double value)
{
    try {
        QSqlQuery query;
        query.prepare("INSERT INTO member_accounts (customer_id, card_type,value) VALUES (:cid, :type,:value)");
        query.bindValue(":cid",coustomer_id);
        query.bindValue(":type",card_type);
        query.bindValue(":value",value);
        if (!query.exec()) {throw query.lastError();}
        return true;
    } catch (const QSqlError &e) {
        qDebug() << "创建账户失败" << e.text();
        return false;

    }


}



// 删除会员
bool MemberService::deleteMember(int customerId) {
    QSqlQuery query;
    // 依赖数据库的外键级联删除 (ON DELETE CASCADE)，只需删主表
    query.prepare("DELETE FROM customers WHERE customer_id = :cid");
    query.bindValue(":cid", customerId);
    return query.exec();
}

// 获取历史记录
QList<QVariantMap> MemberService::getRecentLogs(int customerId, int limit) {
    QList<QVariantMap> logs;
    QSqlQuery query;
    query.prepare("SELECT cl.consume_date, cl.consume_type, cl.consume_amount, cl.remark "
                  "FROM consume_logs cl "
                  "JOIN member_accounts ma ON cl.account_id = ma.account_id "
                  "WHERE ma.customer_id = :cid "
                  "ORDER BY cl.consume_date DESC LIMIT :limit");
    query.bindValue(":cid", customerId);
    query.bindValue(":limit", limit);

    if (query.exec()) {
        while (query.next()) {
            QVariantMap map;
            map["date"] = query.value(0).toDateTime().toString("yyyy-MM-dd hh:mm");
            map["type"] = query.value(1).toInt();
            map["amount"] = query.value(2).toDouble();
            map["remark"] = query.value(3).toString();
            logs.append(map);
        }
    }
    return logs;
}