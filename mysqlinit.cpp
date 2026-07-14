#include "mysqlinit.h"

mysqlInit::mysqlInit(QObject* parent) {
    _mysql =new mysql();
     qDebug()<<"Init connection successful!";
}
mysqlInit::~mysqlInit(){
    delete _mysql;
}
void mysqlInit::create_Customers_Table() {
    QString queryString = QString(
        "CREATE TABLE  IF NOT EXISTS `customers` ("
        "`customer_id` INT AUTO_INCREMENT PRIMARY KEY COMMENT '客户唯一编号',"
        "`name` VARCHAR(50) NOT NULL COMMENT '客户姓名',"
        "`phone` VARCHAR(20) NOT NULL COMMENT '手机号',"
        "`register_date` DATETIME DEFAULT CURRENT_TIMESTAMP COMMENT '建档/注册日期',"
        "UNIQUE KEY `uk_phone` (`phone`) COMMENT '手机号设为唯一索引，防止重复录入'"
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='客户基础信息表';"
        );
    if(!_mysql->execute(queryString).exec()) //执行创建表格语句
    {
        qDebug()<<"Customerstable create error";
    }
    else
    {
        qDebug()<<"Customerstable create success";
    }

}
void mysqlInit::create_MemberAccounts_Table()
{
    QString queryString = QString(
        "CREATE TABLE IF NOT EXISTS `member_accounts` ("
        "`account_id` INT AUTO_INCREMENT PRIMARY KEY COMMENT '账户唯一编号', "
        "`customer_id` INT NOT NULL COMMENT '关联的客户编号', "
        "`card_type` TINYINT UNSIGNED NOT NULL COMMENT '卡类型: 1-剪发次卡, 2-储值会员卡, 3-烫染卡, 4-洗护卡', "
        "`remaining_count` INT DEFAULT 0 COMMENT '剩余次数(仅次卡/套餐卡使用)', "
        "`balance` DECIMAL(10, 2) DEFAULT 0.00 COMMENT '账户余额(仅储值卡使用)', "
        "`last_consume_date` DATETIME DEFAULT NULL COMMENT '最近一次消费时间', "
        "FOREIGN KEY (`customer_id`) REFERENCES `customers`(`customer_id`) ON DELETE CASCADE ON UPDATE CASCADE"
        ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='会员卡账户表';"
        );

    if(!_mysql->execute(queryString).exec()) {
        qDebug() << "MemberAccounts_table create error";
    } else {
        qDebug() << "MemberAccounts_table create success";
    }
}
void mysqlInit::create_Consume_Logs()
{
    QString queryString = QString ("CREATE TABLE IF NOT EXISTS `consume_logs` ("
                  "`log_id` INT AUTO_INCREMENT PRIMARY KEY COMMENT '流水唯一编号', "
                  "`account_id` INT NOT NULL COMMENT '关联的账户编号', "
                  "`consume_date` DATETIME DEFAULT CURRENT_TIMESTAMP COMMENT '消费发生的时间', "
                  "`consume_amount` DECIMAL(10, 2) DEFAULT 0.00 COMMENT '本次消费金额', "
                  "`remark` VARCHAR(255) DEFAULT NULL COMMENT '备注(如: 洗剪吹, 烫染套餐)', "
                  "FOREIGN KEY (`account_id`) REFERENCES `member_accounts`(`account_id`) ON DELETE CASCADE ON UPDATE CASCADE, "
                  "INDEX `idx_consume_date` (`consume_date`) COMMENT '为消费时间建立索引'"
                  ") ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='消费流水记录表';");
    if(!_mysql->execute(queryString).exec()) //执行创建表格语句
    {
        qDebug()<<"Consume_Logs_table create error";
    }
    else
    {
        qDebug()<<"Consume_Logs_table create success";
    }

}
void mysqlInit::create_curCard_view()
{
    QString sql = R"(
CREATE OR REPLACE VIEW v_customer_cards AS
SELECT
    c.name AS customer_name,
    c.phone AS phone_number,
    -- 【逻辑1：处理剪发卡】
    -- 如果是类型1(剪发)，就取它的剩余次数，否则取0。最后用MAX确保只留一个值。
    MAX(CASE WHEN m.card_type = 1 THEN m.remaining_count ELSE 0 END) AS cut_hair_count,
     -- 【逻辑2：处理储值卡】
    -- 如果是类型2(储值)，就取它的余额，否则取0。
    MAX(CASE WHEN m.card_type = 2 THEN m.balance ELSE 0.00 END) AS vip_balance,
    -- 【逻辑3：处理烫染卡】
    -- 如果是类型3(烫染)，取次数。
    MAX(CASE WHEN m.card_type = 3 THEN m.remaining_count ELSE 0 END) AS perm_count,
    -- 顺便把最近消费时间也拿过来（取最新的那个时间）
    MAX(m.last_consume_date) AS last_consume_time
FROM customers c
LEFT JOIN member_accounts m ON c.customer_id = m.customer_id
GROUP BY c.customer_id, c.name, c.phone
    )";

    if(!_mysql->execute(sql).exec()) {
        qDebug() << "curCard_view_create_error";
    } else {
        qDebug() << "curCard_view_create_success";
    }

}

///如果点击最近消费会弹出改用户最近的消费log;用dilog 方式 model +view方式，就是查看完就消失，
///




