#include "view/departmenteditdialog.h"
#include "ui_departmenteditdialog.h"

#include "common/appstyle.h"
#include "viewmodel/departmentviewmodel.h"

#include <QMessageBox>

DepartmentEditDialog::DepartmentEditDialog(Mode mode, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DepartmentEditDialog)
    , m_viewModel(new DepartmentViewModel(this))
    , m_mode(mode)
    , m_departmentId(-1)
{
    ui->setupUi(this);

    setFixedSize(460, 320);
    setWindowTitle(QStringLiteral("编辑科室信息"));

    setupUiStyle();

    connect(ui->saveButton, &QPushButton::clicked, this, &DepartmentEditDialog::onSaveClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &DepartmentEditDialog::onCancelClicked);

    if (m_mode == AddMode) {
        clearForm();
    }

    // Tab 跳转顺序：科室名称 → 科室描述 → 保存 → 取消
    setTabOrder(ui->deptNameEdit, ui->deptDescEdit);
    setTabOrder(ui->deptDescEdit, ui->saveButton);
    setTabOrder(ui->saveButton, ui->cancelButton);

    ui->deptNameEdit->setFocus();
}

DepartmentEditDialog::~DepartmentEditDialog()
{
    delete ui;
}

void DepartmentEditDialog::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));

    const QList<QLabel *> labels = { ui->idLabel, ui->deptNameLabel, ui->deptDescLabel };
    for (QLabel *label : labels) {
        label->setObjectName(QStringLiteral("formLabel"));
        label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

    const int editWidth = 260;
    ui->idEdit->setMinimumWidth(editWidth);
    ui->deptNameEdit->setMinimumWidth(editWidth);
    ui->deptDescEdit->setMinimumWidth(editWidth);

    ui->saveButton->setStyleSheet(AppStyle::primaryButtonStyle());
}

void DepartmentEditDialog::clearForm()
{
    ui->idEdit->setText(QStringLiteral("保存后自动生成"));
    ui->deptNameEdit->clear();
    ui->deptDescEdit->clear();
    clearInvalidMarks();
}

void DepartmentEditDialog::setDepartmentId(int id)
{
    m_departmentId = id;
    fillForm(id);
}

void DepartmentEditDialog::fillForm(int id)
{
    DepartmentData data;
    QString err;
    if (!m_viewModel->departmentById(id, &data, &err)) {
        showWarning(QStringLiteral("提示"), err);
        return;
    }
    ui->idEdit->setText(QString::number(data.id));
    ui->deptNameEdit->setText(data.deptName);
    ui->deptDescEdit->setText(data.deptDesc);
    clearInvalidMarks();
}

void DepartmentEditDialog::markInvalid(const QString &field)
{
    clearInvalidMarks();
    if (field == QStringLiteral("deptName")) {
        ui->deptNameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->deptNameEdit->setFocus();
    }
}

void DepartmentEditDialog::clearInvalidMarks()
{
    ui->deptNameEdit->setStyleSheet(AppStyle::normalInputStyle());
}

void DepartmentEditDialog::onSaveClicked()
{
    clearInvalidMarks();

    DepartmentData data;
    data.id       = (m_mode == EditMode) ? m_departmentId : -1;
    data.deptName = ui->deptNameEdit->text().trimmed();
    data.deptDesc = ui->deptDescEdit->text().trimmed();

    QString err;
    QString invalidField;
    bool ok = false;
    if (m_mode == AddMode) {
        ok = m_viewModel->addDepartment(data, &err, &invalidField);
    } else {
        ok = m_viewModel->updateDepartment(data, &err, &invalidField);
    }

    if (!ok) {
        markInvalid(invalidField);
        showWarning(QStringLiteral("保存失败"), err);
        return;
    }
    accept();
}

void DepartmentEditDialog::onCancelClicked()
{
    reject();
}

void DepartmentEditDialog::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
