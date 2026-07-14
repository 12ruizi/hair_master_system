#include "cur_card.h"
#include "ui_cur_card.h"
#include <QTableView>
#include <QSqlError>
#include<QTableView>
#include <QDialog>
cur_card::cur_card(QWidget *parent)
    : basic_page(parent)
    , ui(new Ui::cur_card)
{
    ui->setupUi(this);
     initModel();
    init_table();
}

void cur_card::init_table()
{
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows); // 整行选中
    ui->tableView->setAlternatingRowColors(true); // 隔行变色
    ui->tableView->horizontalHeader()->setStretchLastSection(true); // 最后一列自动拉伸填满
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers); // 禁止用户直接编辑表格
    ui->tableView->setModel(_model);
     ui->tableView->hideColumn(0);
    // ui->tableView->hideColumn(3);
     ui->tableView->hideColumn(5);

}

cur_card::~cur_card()
{
    delete ui;
}
void cur_card::initModel(){
    _model = new QSqlTableModel(this);
    _model->setTable("v_member_summary"); // 绑定表名
    _model->setHeaderData(_model->fieldIndex("name"), Qt::Horizontal, "客户姓名");
    _model->setHeaderData(_model->fieldIndex("phone"), Qt::Horizontal, "手机号");
    _model->setHeaderData(_model->fieldIndex("cut_count"), Qt::Horizontal, "剪发剩余次数"); // 对应 cut_hair_count
    _model->setHeaderData(_model->fieldIndex("vip_balance"), Qt::Horizontal, "储值余额");     // 对应 vip_balance
    _model->setHeaderData(_model->fieldIndex("perm_count"), Qt::Horizontal, "烫染剩余次数"); // 对应 perm_count
}

void cur_card::onPageShow()
{
    qDebug() << "会员页面已激活，正在刷新数据...";
    _model->select();
    qDebug()<<"数据库的名字:"<<QSqlDatabase::QSqlDatabase::database().databaseName();
    qDebug() << "查询结果：" << _model->lastError().text();


}
void cur_card::on_add_pushButton_clicked()
{
    QDialog *_dialog =new QDialog(this);


}


void cur_card::on_pushButton_2_clicked()
{
    QSqlTableModel
    QModelIndexList selected = _view->selectionModel()->selectedRows();

    if (selected.isEmpty()) {
        QMessageBox::warning(this, "提示", "请先在表格中选中一位会员！");
        return;
    }

    // 2. 获取选中行的 customer_id (假设在第0列)
    int row = selected.at(0).row();
    int customerId = _model->data(_model->index(row, 0)).toInt();
    QString name = _model->data(_model->index(row, 1)).toString(); // 获取名字用于提示

    // 3. 弹出消费选择框 (这里为了演示简单，用代码构建一个简单的 Dialog)
    QDialog *consumeDlg = new QDialog(this);
    consumeDlg->setWindowTitle(QString("为 [%1] 进行消费").arg(name));

    QVBoxLayout *layout = new QVBoxLayout(consumeDlg);

    // 下拉框选择类型
    QComboBox *typeBox = new QComboBox(consumeDlg);
    typeBox->addItem("剪发 (次卡)", 1); // itemText, userData(对应数据库card_type)
    typeBox->addItem("烫染 (次卡)", 3);
    typeBox->addItem("储值充值", 2);
    layout->addWidget(new QLabel("消费项目:"));
    layout->addWidget(typeBox);

    // 输入框输入数量/金额
    QSpinBox *amountSpin = new QSpinBox(consumeDlg);
    amountSpin->setRange(1, 1000);
    layout->addWidget(new QLabel("数量/金额:"));
    layout->addWidget(amountSpin);

    // 确认按钮
    QPushButton *okBtn = new QPushButton("确认消费", consumeDlg);
    layout->addWidget(okBtn);

    // 4. 连接确认按钮的信号
    connect(okBtn, &QPushButton::clicked, this, [=]() {
        int cardType = typeBox->currentData().toInt();
        int amount = amountSpin->value();

        // 调用实际的处理函数
        handleConsumeLogic(customerId, cardType, amount);

        consumeDlg->accept(); // 关闭窗口
    });

    consumeDlg->exec(); // 模态显示



}

