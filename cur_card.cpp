#include "cur_card.h"
#include "ui_cur_card.h"
#include <QSqlError>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSpinBox>
#include <QComboBox>
#include <QLabel>
#include <QMessageBox>
#include <QLineEdit>
#include <QHeaderView>
#include <QTimer>
#include <QApplication>
#include "mainwindow.h"
#include "memberservice.h"
#include<QString>
#include <QSqlTableModel>
cur_card::cur_card(QWidget *parent)
    : basic_page(parent)
    , ui(new Ui_cur_card)
    , _model(nullptr)
{
    ui->setupUi(this);
    initModel();
    init_table();
}

void cur_card::init_table()
{    ui->tableView->setModel(_model);
    // 自动适配列宽
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);

    //ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection); // 单选
    ui->tableView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    // 所有列自动均分铺满整个表格宽度
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // 行高统一美化
    ui->tableView->verticalHeader()->setDefaultSectionSize(30);
    // 隐藏不需要的主键列
    ui->tableView->hideColumn(0);
}
cur_card::~cur_card()
{
    delete ui;
}
void cur_card::initModel()
{
    _model =new QStandardItemModel(this);
    // 固定6列表头
    QStringList headers = {"客户ID","姓名","手机号","剪发次数","储值余额","最近消费"};
    _model->setHorizontalHeaderLabels(headers);
    QList<CustomerRow> dataList = MemberService::rowList();
    // 逐行插入
    for (int i = 0; i < dataList.size(); i++)
    {
        const auto &row = dataList[i];
        QStandardItem *idItem = new QStandardItem(QString::number(row.id));
        _model->setItem(i, 0, idItem);
        _model->setItem(i, 1, new QStandardItem(row.name));
        _model->setItem(i, 2, new QStandardItem(row.phone));
        // 剪发次数：强转int + 次（业务保证无小数）
        QString cutStr = QString::number(static_cast<int>(row.cutCount)) + "次";
        QStandardItem *cutItem = new QStandardItem(cutStr);
        cutItem->setTextAlignment(Qt::AlignCenter);
        _model->setItem(i, 3, cutItem);

        // 储值余额：固定两位小数 + 元
        QString balStr = QString::number(row.balance, 'f', 2) + "元";
        QStandardItem *balItem = new QStandardItem(balStr);
        balItem->setTextAlignment(Qt::AlignCenter);
        _model->setItem(i, 4, balItem);
        QString dateStr = row.lastDate.toString("yyyy-MM-dd hh:mm:ss");
        if (dateStr.isEmpty()) dateStr = "-"; // 防止空日期不显示
        QStandardItem *dateItem = new QStandardItem(dateStr);
        dateItem->setTextAlignment(Qt::AlignCenter);
        _model->setItem(i, 5, dateItem);
    }

}

void cur_card::onPageShow()
{
    qDebug() << "会员页面刷新数据";
    // 1. 清空模型全部原有内容（表头会保留，只清单元格数据）
    _model->removeRows(0, _model->rowCount());
    // 2. 重新从数据库查询最新汇总数据
    QList<CustomerRow> dataList = MemberService::rowList();
    // 3. 循环逐条插入新数据
    for (int i = 0; i < dataList.size(); ++i)
    {
        const auto &row = dataList[i];
        QStandardItem *idItem = new QStandardItem(QString::number(row.id));
        _model->setItem(i, 0, idItem);
        // 姓名
        QStandardItem *nameItem = new QStandardItem(row.name);
        _model->setItem(i, 1, nameItem);
        // 手机号
        QStandardItem *phoneItem = new QStandardItem(row.phone);

        _model->setItem(i, 2, phoneItem);

        // 剪发次数：强转int + 次（业务保证无小数）
        QString cutStr = QString::number(static_cast<int>(row.cutCount)) + "次";
        QStandardItem *cutItem = new QStandardItem(cutStr);
        cutItem->setTextAlignment(Qt::AlignCenter);
        _model->setItem(i, 3, cutItem);

        // 储值余额：固定两位小数 + 元
        QString balStr = QString::number(row.balance, 'f', 2) + "元";
        QStandardItem *balItem = new QStandardItem(balStr);
        balItem->setTextAlignment(Qt::AlignCenter);
        _model->setItem(i, 4, balItem);
        QString dateStr = row.lastDate.toString("yyyy-MM-dd hh:mm:ss");
        if (dateStr.isEmpty()) dateStr = "-"; // 防止空日期不显示
        QStandardItem *dateItem = new QStandardItem(dateStr);
        dateItem->setTextAlignment(Qt::AlignCenter);
        _model->setItem(i, 5, dateItem);

    }

}
// 全局自动注册模块（完全不修改主窗口）
__attribute__((used))
struct RegisterCurCard
{
    RegisterCurCard()
    {
        QTimer::singleShot(0, [](){
            QList<QWidget*> topWin = qApp->topLevelWidgets();
            MainWindow* mainWin = nullptr;
            for(auto w : topWin)
            {
                mainWin = qobject_cast<MainWindow*>(w);
                if(mainWin) break;
            }
            if(!mainWin) return;
            QTreeWidget* tree = mainWin->getTreeWidget();
            QTreeWidgetItem* parent = nullptr;
            for(int i=0;i<tree->topLevelItemCount();i++)
            {
                auto item = tree->topLevelItem(i);
                if(item->data(0,Qt::UserRole).toString() == "root_member")
                {
                    parent = item;
                    break;
                }
            }
            if(!parent) return;
            mainWin->Register_mainW_treeItem(
                parent,
                "会员档案",
                "route_member_card",
                [](QWidget* p)->basic_page*{
                    return new cur_card(p);
                }
                );
        });
    }
} g_autoRegCard;




//消费记录
void cur_card::on_tableView_doubleClicked(const QModelIndex &index)
{
    const int LOG_COLUMN_INDEX = 5;
    // 2. 核心判断：只有双击的是指定列，才执行后续操作
    if (index.column() != LOG_COLUMN_INDEX) {
        return;
    }
    // 3. 获取当前行的数据
    int row = index.row();
    int accountId = _model->data(_model->index(row, 0)).toInt();
    QString name = _model->data(_model->index(row, 1)).toString();
    // 4. 调用显示日志的函数
    showConsumeLogs(accountId, name);
}


void cur_card::showConsumeLogs(int customerId, const QString &name)
{
    QDialog dlg(this);
    dlg.setWindowTitle(QString("%1 - 近期消费记录").arg(name));
    dlg.resize(600, 400);
    QVBoxLayout *layout = new QVBoxLayout(&dlg);
    QTableView *logView = new QTableView(&dlg);
    layout->addWidget(logView);
    QSqlQueryModel *logModel = new QSqlQueryModel(&dlg);
    QString sql = R"(
        SELECT
            DATE_FORMAT(consume_date, '%Y-%m-%d %H:%i') AS '时间',

            -- 转换卡片类型：假设 1是剪发卡，2是会员卡/充值卡（根据你的实际业务调整数字）
            CASE card_type
                WHEN 1 THEN '剪发卡'
                WHEN 2 THEN '充值卡'
                ELSE '未知'
            END AS '卡的类型',

            -- 转换操作类型并拼接金额
            CONCAT(
                CASE consume_type
                    WHEN 1 THEN '充值 +'
                    WHEN 0 THEN '消费 -'
                    ELSE ''
                END,
                ABS(consume_amount) -- 使用绝对值，避免显示负号
            ) AS '操作类型+金额',

            remark AS '备注'

        FROM consume_logs
        WHERE customer_id = :cid
        ORDER BY consume_date DESC
        LIMIT 50
    )";

    // 2. 使用 QSqlQuery 执行查询并绑定参数
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(":cid", customerId);
    if (!query.exec()) {
        qDebug() << "SQL Error:" << query.lastError().text();
        return;
    }
    // 3. 将查询结果设置给 Model
    logModel->setQuery(query);

    // 4. 检查是否有数据
    if (logModel->rowCount() == 0) {
        QMessageBox::information(this, "提示", "该用户暂无消费记录");
        return;
    }

    // 5. 设置表格样式
    logView->setModel(logModel);
    logView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    logView->setSelectionBehavior(QAbstractItemView::SelectRows);
    logView->setEditTriggers(QAbstractItemView::NoEditTriggers); // 禁止编辑
    // 检查是否有数据
    if (logModel->rowCount() == 0) {
        QMessageBox::information(this, "提示", "该用户暂无消费记录");
        return;
    }
    dlg.exec();
}




// 新增会员弹窗
void cur_card::on_btnAdd_clicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle("新增会员档案");
    QVBoxLayout* lay = new QVBoxLayout(&dlg);

    QLineEdit* edtName = new QLineEdit(&dlg); edtName->setPlaceholderText("姓名");
    QLineEdit* edtPhone = new QLineEdit(&dlg); edtPhone->setPlaceholderText("手机号");
    QComboBox* cbxType = new QComboBox(&dlg);
    cbxType->addItem("剪发次卡", 1);
    cbxType->addItem("储值会员卡", 2);
    cbxType->addItem("烫染次卡", 3);
    QLineEdit*numberPrice = new QLineEdit(&dlg); numberPrice ->setPlaceholderText("金额/次数");
    lay->addWidget(edtName); lay->addWidget(edtPhone); lay->addWidget(cbxType);
    lay->addWidget(numberPrice);
    QPushButton* btnOk = new QPushButton("确认添加", &dlg);
    QPushButton* btnCancel = new QPushButton("取消",&dlg);
    lay->addWidget(btnOk); lay->addWidget(btnCancel);
    connect (btnCancel,&QPushButton::clicked,[&](){
        dlg.reject();
    });
    connect(btnOk, &QPushButton::clicked, [&](){
        if(MemberService::addNewMember(edtName->text(), edtPhone->text(), cbxType->currentData().toInt(),numberPrice->text().toInt())
            ){
            QMessageBox::information(this, "成功", "会员添加成功");
            dlg.accept();
            onPageShow(); // 刷新表格
        } else {
            QMessageBox::critical(this, "失败", "添加失败，请检查手机号是否重复");
        }
    });

    dlg.exec();
}


// 扣费充值弹窗
void cur_card::on_btnConsume_clicked()
{
    QModelIndexList selectRows = ui->tableView->selectionModel()->selectedRows();
    if(selectRows.isEmpty())
    {
        QMessageBox::warning(this, "提示", "请先选中一条会员记录");
        return;
    }

    QModelIndex selectedIdx = selectRows.first();
    int realModelRow = selectedIdx.row();
    QVariant cellData = _model->data(_model->index(realModelRow, 0));
    int cid = cellData.toInt();
    if(cid <= 0)
    {
        QMessageBox::warning(this,"错误","未获取到有效客户ID，请重新选择行！");
        return;
    }
    QString name = _model->data(_model->index(realModelRow, 1)).toString();
    QDialog dlg(this);
    dlg.setWindowTitle(QString("操作：%1").arg(name));
    dlg.setMinimumSize(340,260);
    dlg.setSizeGripEnabled(true);
    QVBoxLayout* lay = new QVBoxLayout(&dlg);
    lay->setContentsMargins(20,20,20,20);
    lay->setSpacing(12);
    // 0 1 充值消费   1  2 剪发 和会员
    QComboBox* cbxOpt = new QComboBox;
    cbxOpt->addItem("剪发卡消费", QVariant::fromValue(QList<int>{0, 1}));
    cbxOpt->addItem("会员卡消费", QVariant::fromValue(QList<int>{0, 2}));
    cbxOpt->addItem("剪发卡充值", QVariant::fromValue(QList<int>{1, 1}));
    cbxOpt->addItem("会员卡充值", QVariant::fromValue(QList<int>{1, 2}));

    lay->addWidget(new QLabel("操作类型"));
    lay->addWidget(cbxOpt);

    QSpinBox* spNum = new QSpinBox;
    spNum->setRange(1,9999);
    lay->addWidget(new QLabel("数量/金额"));
    lay->addWidget(spNum);
    QLineEdit * remarkEdit = new QLineEdit(&dlg);
    remarkEdit->setPlaceholderText("备注");
    lay->addWidget(remarkEdit);
    QHBoxLayout* layBtn = new QHBoxLayout;
    layBtn->addStretch(1);
    QPushButton* btnOk = new QPushButton("确认");
    layBtn->addWidget(btnOk);
    lay->addLayout(layBtn);

    //？？？这里可以稍微加一下判断，如果是什么消费或者充值，就添加一下单位
    // 初始化触发一次
    cbxOpt->setCurrentIndex(0);
    connect(btnOk, &QPushButton::clicked, [&](){
        QString tip = cbxOpt->currentText() + QString::number(spNum->value());
        if(QMessageBox::question(&dlg, "确认", tip) == QMessageBox::Yes)
        {
            QList<QVariant> varList = cbxOpt->currentData().toList();
            int opFlag = varList[0].toInt();//充值消费
            int target = varList[1].toInt();//卡片类型
            qDebug()<<"充值(1)消费(0):"<<opFlag<<"剪发(1)充值卡(2)"<<target<<"_______________cur_card.cpp";
            int inputNum = spNum->value();
            int finalNum=(opFlag==0)?-inputNum:inputNum;
             int aid=MemberService::find_account_id(cid,target);
            if(aid<=0)
            {
                int creatOk=  MemberService::create_account(cid,target,finalNum);
                if(creatOk)
                {
                    QMessageBox::information(&dlg,"成功","创建成功(会员之前没有该类会员卡的账户");

                    aid = MemberService::find_account_id(cid,target);
                    if(aid <=0)
                    {
                          QMessageBox::critical(&dlg,"失败","会员之前没有该类会员卡的账户，创建成功但是id获取失败，请检查错误（数据库)");
                        return;
                    }

                }
                else{

                    QMessageBox::critical(&dlg,"失败","会员之前没有该类会员卡的账户，且创建失败，请检查错误（数据库)");
                    return ;
                }

            }
            if (opFlag == 0) {
                double balance = MemberService::getAccountBalance(aid);
                if (balance + finalNum < 0) {
                    QMessageBox::critical(&dlg, "失败", "余额不足");
                    return;
                }
            }
            bool ok = MemberService::processTransaction(cid,aid,target, opFlag,finalNum ,remarkEdit->text());
            if(ok)
            {
                QMessageBox::information(&dlg, "成功", "操作完成");
                dlg.accept();
            }
            else
            {
                QMessageBox::critical(&dlg, "失败", "数据库错误");
            }

        }
    });
    if (dlg.exec() == QDialog::Accepted) {
        onPageShow();
    }

}

//刷新表格
void cur_card::on_btnRefresh_clicked()
{
    onPageShow();
    QMessageBox::information(this,"刷新","刷新完成");
    //???添加一个刷新完成的弹出窗口；
}

//删除会员
void cur_card::on_btnDelete_clicked()
{
    QItemSelectionModel *selModel = ui->tableView->selectionModel(); // 或者你定义的 _selectionModel

    if (!selModel->hasSelection()) {
        QMessageBox::warning(this, "提示", "请先选择要删除的会员行");
        return;
    }


    QModelIndexList selectedIndexes = selModel->selectedRows();
    if (selectedIndexes.isEmpty()) {
        return;
    }
    QModelIndex index = selectedIndexes.at(0);
    int customerId = _model->data(_model->index(index.row(), 0)).toInt();
    QString name = _model->data(_model->index(index.row(),1)).toString();
    if (QMessageBox::question(this, "警告", QString("确定永久删除该会员(名字：%1)?").arg(name)) != QMessageBox::Yes) {
        return;
    }
    bool success = MemberService::deleteMember(customerId);
    if (success) {
        _model->removeRow(index.row());
         onPageShow();
        QMessageBox::information(this, "成功", "会员已删除");
    } else {
        QMessageBox::critical(this, "错误", "数据库删除失败");
    }

}
