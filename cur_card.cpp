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
{
    ui->tableView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableView->setModel(_model);

    // 所有列自动均分铺满整个表格宽度
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // 行高统一美化
    ui->tableView->verticalHeader()->setDefaultSectionSize(30);
    // 隐藏不需要的主键列
    ui->tableView->hideColumn(0);
    ui->tableView->hideColumn(5);
}

cur_card::~cur_card()
{
    delete ui;
}

void cur_card::initModel()
{
    _model = new QSqlTableModel(this);
    _model->setTable("v_member_summary");

    _model->setHeaderData(_model->fieldIndex("name"), Qt::Horizontal, "客户姓名");
    _model->setHeaderData(_model->fieldIndex("phone"), Qt::Horizontal, "手机号");
    _model->setHeaderData(_model->fieldIndex("cut_count"), Qt::Horizontal, "剪发剩余次数");
    _model->setHeaderData(_model->fieldIndex("vip_balance"), Qt::Horizontal, "储值余额");
    _model->setHeaderData(_model->fieldIndex("perm_count"), Qt::Horizontal, "烫染剩余次数");
}

void cur_card::onPageShow()
{
    qDebug() << "会员页面刷新数据";
    _model->select();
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
// 新增会员弹窗
void cur_card::on_btnAdd_clicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle("新增会员档案");
    dlg.setMinimumSize(360, 300);
    dlg.setSizeGripEnabled(true);

    QVBoxLayout* mainLayout = new QVBoxLayout(&dlg);
    mainLayout->setSpacing(14);
    mainLayout->setContentsMargins(24,24,24,24);

    // 姓名
    QHBoxLayout* layName = new QHBoxLayout;
    QLabel* labName = new QLabel("姓名：");
    labName->setFixedWidth(70);
    QLineEdit* edtName = new QLineEdit;
    edtName->setPlaceholderText("请输入姓名");
    layName->addWidget(labName);
    layName->addWidget(edtName, 1);
    mainLayout->addLayout(layName);

    // 手机号
    QHBoxLayout* layPhone = new QHBoxLayout;
    QLabel* labPhone = new QLabel("手机号：");
    labPhone->setFixedWidth(70);
    QLineEdit* edtPhone = new QLineEdit;
    edtPhone->setPlaceholderText("11位手机号码");
    layPhone->addWidget(labPhone);
    layPhone->addWidget(edtPhone, 1);
    mainLayout->addLayout(layPhone);

    // 开卡类型
    QComboBox* cbxType = new QComboBox;
    cbxType->addItem("剪发次卡", 1);
    cbxType->addItem("储值会员卡", 2);
    cbxType->addItem("烫染次卡", 3);
    mainLayout->addWidget(cbxType);

    // 底部按钮靠右
    QHBoxLayout* layBtn = new QHBoxLayout;
    layBtn->addStretch(1);
    QPushButton* btnOk = new QPushButton("确认添加");
    QPushButton* btnCancel = new QPushButton("取消");
    layBtn->addWidget(btnOk);
    layBtn->addSpacing(12);
    layBtn->addWidget(btnCancel);
    mainLayout->addLayout(layBtn);

    connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);
    connect(btnOk, &QPushButton::clicked, [&](){
        QString name = edtName->text().trimmed();
        QString phone = edtPhone->text().trimmed();
        int type = cbxType->currentData().toInt();
        if(name.isEmpty())
        {
            QMessageBox::warning(&dlg, "提示", "姓名不能为空");
            return;
        }
        if(phone.size() != 11)
        {
            QMessageBox::warning(&dlg, "提示", "手机号必须11位");
            return;
        }
        // 此处执行insert插入数据库
        QMessageBox::information(&dlg, "完成", "会员创建成功");
        dlg.accept();
    });
    dlg.exec();
    onPageShow();
}

//新增会员操作；
//void add_vip(QString name ,QString number,)





// 扣费充值弹窗
void cur_card::on_btnConsume_clicked()
{
    QModelIndexList selectRows = ui->tableView->selectionModel()->selectedRows();
    if(selectRows.isEmpty())
    {
        QMessageBox::warning(this, "提示", "请先选中一条会员记录");
        return;
    }
    int row = selectRows.first().row();
    int cid = _model->data(_model->index(row, 0)).toInt();
    QString name = _model->data(_model->index(row, 1)).toString();

    QDialog dlg(this);
    dlg.setWindowTitle(QString("操作：%1").arg(name));
    dlg.setMinimumSize(340,260);
    dlg.setSizeGripEnabled(true);
    QVBoxLayout* lay = new QVBoxLayout(&dlg);
    lay->setContentsMargins(20,20,20,20);
    lay->setSpacing(12);

    QComboBox* cbxOpt = new QComboBox;
    cbxOpt->addItem("剪发/消费", 1);
    cbxOpt->addItem("储值充值", 2);
    lay->addWidget(new QLabel("操作类型"));
    lay->addWidget(cbxOpt);

    QSpinBox* spNum = new QSpinBox;
    spNum->setRange(1,9999);
    lay->addWidget(new QLabel("数量/金额"));
    lay->addWidget(spNum);

    QHBoxLayout* layBtn = new QHBoxLayout;
    layBtn->addStretch(1);
    QPushButton* btnOk = new QPushButton("确认");
    layBtn->addWidget(btnOk);
    lay->addLayout(layBtn);

    connect(btnOk, &QPushButton::clicked, [&](){
        QString tip = cbxOpt->currentText() + QString::number(spNum->value());
        if(QMessageBox::question(&dlg, "确认", tip) == QMessageBox::Yes)
        {
            // 数据库update逻辑
            dlg.accept();
        }
    });
    dlg.exec();
    onPageShow();
}

//刷新表格
void cur_card::on_btnRefresh_clicked()
{
    _model->select();
    QMessageBox::information(this, "提示", "列表已刷新");
}

//删除会员
void cur_card::on_btnDelete_clicked()
{
    QModelIndexList sel = ui->tableView->selectionModel()->selectedRows();
    if(sel.isEmpty())
    {
        QMessageBox::warning(this, "提示", "请选择要删除的行");
        return;
    }
    if(QMessageBox::question(this, "警告", "确定永久删除该会员？") != QMessageBox::Yes)
        return;
    int r = sel.first().row();
    _model->removeRow(r);
    _model->submitAll();
    onPageShow();
}

