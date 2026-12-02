#include "view/doctorwindow.h"
#include "ui_doctorwindow.h"

#include "common/appstyle.h"
#include "common/tableutils.h"
#include "viewmodel/doctorviewmodel.h"
#include "viewmodel/doctortablemodel.h"
#include "view/doctoreditdialog.h"

#include <QMessageBox>

DoctorWindow::DoctorWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DoctorWindow)
    , m_viewModel(new DoctorViewModel(this))
{
    ui->setupUi(this);

    setFixedSize(860, 580);
    setWindowTitle(QStringLiteral("医生管理"));

    // 去掉标题栏右上角的“?”上下文帮助按钮，保留关闭按钮
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupUiStyle();

    ui->doctorTableView->setModel(m_viewModel->tableModel());
    TableUtils::applyStyle(ui->doctorTableView, QStringLiteral("暂无医生数据"));

    connect(ui->backButton, &QPushButton::clicked, this, &DoctorWindow::onBackClicked);
    connect(ui->searchButton, &QPushButton::clicked, this, &DoctorWindow::onSearchClicked);
    connect(ui->addButton, &QPushButton::clicked, this, &DoctorWindow::onAddClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &DoctorWindow::onDeleteClicked);
    connect(ui->modifyButton, &QPushButton::clicked, this, &DoctorWindow::onModifyClicked);
    connect(ui->searchEdit, &QLineEdit::returnPressed, this, &DoctorWindow::onSearchClicked);

    // Tab 跳转顺序：搜索框 → 查找 → 添加 → 删除 → 修改 → 表格
    setTabOrder(ui->searchEdit, ui->searchButton);
    setTabOrder(ui->searchButton, ui->addButton);
    setTabOrder(ui->addButton, ui->deleteButton);
    setTabOrder(ui->deleteButton, ui->modifyButton);
    setTabOrder(ui->modifyButton, ui->doctorTableView);

    if (!m_viewModel->loadAll()) {
        showWarning(QStringLiteral("加载失败"), m_viewModel->lastError());
    }
    TableUtils::resizeColumnsToContents(ui->doctorTableView);
    refreshStatus();
}

DoctorWindow::~DoctorWindow()
{
    delete ui;
}

void DoctorWindow::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->backButton->setStyleSheet(AppStyle::backButtonStyle());
    ui->deleteButton->setStyleSheet(AppStyle::dangerButtonStyle());
    ui->statusLabel->setStyleSheet(QStringLiteral(
        "QLabel { color: #8A9099; font-size: 12px; background-color: transparent; }"));
}

void DoctorWindow::refreshStatus()
{
    ui->statusLabel->setText(QStringLiteral("共 %1 条记录")
                                 .arg(m_viewModel->tableModel()->rowCount()));
}

int DoctorWindow::currentSelectedRow() const
{
    const QModelIndexList list = ui->doctorTableView->selectionModel()->selectedRows();
    if (list.isEmpty()) {
        return -1;
    }
    return list.first().row();
}

void DoctorWindow::onBackClicked()
{
    close();
}

void DoctorWindow::onSearchClicked()
{
    if (!m_viewModel->search(ui->searchEdit->text())) {
        showWarning(QStringLiteral("查找失败"), m_viewModel->lastError());
        return;
    }
    TableUtils::resizeColumnsToContents(ui->doctorTableView);
    refreshStatus();
}

void DoctorWindow::onAddClicked()
{
    DoctorEditDialog dialog(DoctorEditDialog::AddMode, this);
    if (dialog.exec() == QDialog::Accepted) {
        TableUtils::resizeColumnsToContents(ui->doctorTableView);
        refreshStatus();
    }
}

void DoctorWindow::onModifyClicked()
{
    const int row = currentSelectedRow();
    if (row < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("请先在表格中选中要修改的医生"));
        return;
    }

    const int id = m_viewModel->tableModel()->idAt(row);
    if (id < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("未获取到有效的医生记录"));
        return;
    }

    DoctorEditDialog dialog(DoctorEditDialog::EditMode, this);
    dialog.setDoctorId(id);
    if (dialog.exec() == QDialog::Accepted) {
        TableUtils::resizeColumnsToContents(ui->doctorTableView);
        refreshStatus();
    }
}

void DoctorWindow::onDeleteClicked()
{
    const int row = currentSelectedRow();
    if (row < 0) {
        showWarning(QStringLiteral("提示"), QStringLiteral("请先在表格中选中要删除的医生"));
        return;
    }

    const int id = m_viewModel->tableModel()->idAt(row);
    const QString name = m_viewModel->tableModel()->doctorAt(row).name;

    QMessageBox box(QMessageBox::Question, QStringLiteral("删除确认"),
                    QStringLiteral("确定要删除医生「%1」吗？删除后不可恢复。").arg(name),
                    QMessageBox::Yes | QMessageBox::No, this);
    box.setButtonText(QMessageBox::Yes, QStringLiteral("确定删除"));
    box.setButtonText(QMessageBox::No, QStringLiteral("取消"));
    if (box.exec() != QMessageBox::Yes) {
        return;
    }

    QString err;
    if (!m_viewModel->deleteDoctor(id, &err)) {
        showWarning(QStringLiteral("删除失败"), err);
        return;
    }

    refreshStatus();
    showInfo(QStringLiteral("提示"), QStringLiteral("删除成功"));
}

void DoctorWindow::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}

void DoctorWindow::showInfo(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Information, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
