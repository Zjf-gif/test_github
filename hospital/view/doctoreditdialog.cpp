#include "view/doctoreditdialog.h"
#include "ui_doctoreditdialog.h"

#include "common/appstyle.h"
#include "viewmodel/doctorviewmodel.h"

#include <QHash>
#include <QMessageBox>

DoctorEditDialog::DoctorEditDialog(Mode mode, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DoctorEditDialog)
    , m_viewModel(new DoctorViewModel(this))
    , m_mode(mode)
    , m_doctorId(-1)
{
    ui->setupUi(this);

    setFixedSize(460, 380);
    setWindowTitle(QStringLiteral("编辑医生信息"));

    setupUiStyle();
    loadDepartments();

    connect(ui->saveButton, &QPushButton::clicked, this, &DoctorEditDialog::onSaveClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &DoctorEditDialog::onCancelClicked);

    if (m_mode == AddMode) {
        clearForm();
    }

    // Tab 跳转顺序：姓名 → 科室 → 职称 → 手机号 → 保存 → 取消
    setTabOrder(ui->nameEdit, ui->departmentComboBox);
    setTabOrder(ui->departmentComboBox, ui->titleComboBox);
    setTabOrder(ui->titleComboBox, ui->phoneEdit);
    setTabOrder(ui->phoneEdit, ui->saveButton);
    setTabOrder(ui->saveButton, ui->cancelButton);

    ui->nameEdit->setFocus();
}

DoctorEditDialog::~DoctorEditDialog()
{
    delete ui;
}

void DoctorEditDialog::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));

    const QList<QLabel *> labels = { ui->idLabel, ui->nameLabel, ui->departmentLabel,
                                     ui->titleLabel2, ui->phoneLabel };
    for (QLabel *label : labels) {
        label->setObjectName(QStringLiteral("formLabel"));
        label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

    const int editWidth = 260;
    ui->idEdit->setMinimumWidth(editWidth);
    ui->nameEdit->setMinimumWidth(editWidth);
    ui->departmentComboBox->setMinimumWidth(editWidth);
    ui->titleComboBox->setMinimumWidth(editWidth);
    ui->phoneEdit->setMinimumWidth(editWidth);

    ui->saveButton->setStyleSheet(AppStyle::primaryButtonStyle());
}

void DoctorEditDialog::loadDepartments()
{
    ui->departmentComboBox->clear();
    const QHash<int, QString> map = m_viewModel->departmentMap();
    QHash<int, QString>::const_iterator it = map.constBegin();
    for (; it != map.constEnd(); ++it) {
        ui->departmentComboBox->addItem(it.value(), it.key());
    }
    if (ui->departmentComboBox->count() == 0) {
        ui->departmentComboBox->addItem(QStringLiteral("未分配科室"), -1);
    }
}

void DoctorEditDialog::clearForm()
{
    ui->idEdit->setText(QStringLiteral("保存后自动生成"));
    ui->nameEdit->clear();
    ui->departmentComboBox->setCurrentIndex(0);
    ui->titleComboBox->setCurrentIndex(0);
    ui->phoneEdit->clear();
    clearInvalidMarks();
}

void DoctorEditDialog::setDoctorId(int id)
{
    m_doctorId = id;
    fillForm(id);
}

void DoctorEditDialog::fillForm(int id)
{
    DoctorData data;
    QString err;
    if (!m_viewModel->doctorById(id, &data, &err)) {
        showWarning(QStringLiteral("提示"), err);
        return;
    }

    ui->idEdit->setText(QString::number(data.id));
    ui->nameEdit->setText(data.name);

    const int deptIndex = ui->departmentComboBox->findData(data.departmentId);
    ui->departmentComboBox->setCurrentIndex(deptIndex >= 0 ? deptIndex : 0);

    const int titleIndex = ui->titleComboBox->findText(data.title);
    ui->titleComboBox->setCurrentIndex(titleIndex >= 0 ? titleIndex : 0);

    ui->phoneEdit->setText(data.phone);
    clearInvalidMarks();
}

void DoctorEditDialog::markInvalid(const QString &field)
{
    clearInvalidMarks();
    if (field == QStringLiteral("name")) {
        ui->nameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->nameEdit->setFocus();
    } else if (field == QStringLiteral("phone")) {
        ui->phoneEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->phoneEdit->setFocus();
    }
}

void DoctorEditDialog::clearInvalidMarks()
{
    ui->nameEdit->setStyleSheet(AppStyle::normalInputStyle());
    ui->phoneEdit->setStyleSheet(AppStyle::normalInputStyle());
}

void DoctorEditDialog::onSaveClicked()
{
    clearInvalidMarks();

    DoctorData data;
    data.id           = (m_mode == EditMode) ? m_doctorId : -1;
    data.name         = ui->nameEdit->text().trimmed();
    data.departmentId = ui->departmentComboBox->currentData().toInt();
    data.title        = ui->titleComboBox->currentText();
    data.phone        = ui->phoneEdit->text().trimmed();

    QString err;
    QString invalidField;
    bool ok = false;
    if (m_mode == AddMode) {
        ok = m_viewModel->addDoctor(data, &err, &invalidField);
    } else {
        ok = m_viewModel->updateDoctor(data, &err, &invalidField);
    }

    if (!ok) {
        markInvalid(invalidField);
        showWarning(QStringLiteral("保存失败"), err);
        return;
    }
    accept();
}

void DoctorEditDialog::onCancelClicked()
{
    reject();
}

void DoctorEditDialog::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
