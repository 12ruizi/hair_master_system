#ifndef MEMBERSERVICE_H
#define MEMBERSERVICE_H
#include <QObject>
#include <QSqlQuery>
#include <QVariantMap>
#include <QList>
#include <QTime>
struct CustomerRow
{
    int id = 0;
    QString name;
    QString phone;
    double cutCount = 0.0;
    double balance = 0.0;
    QDateTime lastDate;
};

class MemberService : public QObject
{
    Q_OBJECT
public:
    //查余额
    static double getAccountBalance(int accountId) ;
    explicit MemberService(QObject *parent = nullptr);
    //会员展示列表（需要行转换成列）
    static QList<CustomerRow> rowList();
    //更具会员id 会员卡类型 充值金额 创建一个新的账户
    static bool create_account(int coustomer_id,int card_type,double value);
   // 根据会员id找到 账户id 在筛选；
    static int find_account_id(int coustomer_id,int card_type);
    // 新增会员（包含客户信息和账户信息的事务处理）
    static bool addNewMember(const QString &name, const QString &phone, int cardType,int number);
    // 执行消费或充值（核心逻辑：更新余额/次数 + 写入日志）
    // amount: 正数表示充值/加次，负数表示消费/扣次 0代表消费 1代表充值
    static bool processTransaction(int coustomer_id,int accountId,int card_type,int consume_type, double amount, const QString &remark);
    //删除会员（级联删除账户和日志）
    static bool deleteMember(int customerId);
    //写入消费日志
    static bool write_consume_log(int coustomer_id,int card_type,int consume_type,double amount,QString remark);
    //获取最近 N 条消费记录
    static QList<QVariantMap> getRecentLogs(int customerId, int limit = 10);
};

#endif // MEMBERSERVICE_H