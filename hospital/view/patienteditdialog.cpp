#include "view/patienteditdialog.h"
#include "ui_patienteditdialog.h"

#include "common/appstyle.h"
#include "viewmodel/patientviewmodel.h"

#include <QDate>
#include <QMessageBox>

PatientEditDialog::PatientEditDialog(Mode mode, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PatientEditDialog)
    , m_viewModel(new PatientViewModel(this))
    , m_mode(mode)
    , m_patientId(-1)
{
    ui->setupUi(this);

    setFixedSize(480, 520);
    setWindowTitle(QStringLiteral("编辑患者信息"));

    setupUiStyle();

    connect(ui->saveButton, &QPushButton::clicked, this, &PatientEditDialog::onSaveClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &PatientEditDialog::onCancelClicked);

    if (m_mode == AddMode) {
        clearForm();
    }

    // Tab 跳转顺序：姓名 → 身份证 → 性别 → 出生日期 → 身高 → 体重 → 手机号 → 保存 → 取消
    setTabOrder(ui->nameEdit, ui->idCardEdit);
    setTabOrder(ui->idCardEdit, ui->genderComboBox);
    setTabOrder(ui->genderComboBox, ui->birthdayEdit);
    setTabOrder(ui->birthdayEdit, ui->heightSpinBox);
    setTabOrder(ui->heightSpinBox, ui->weightSpinBox);
    setTabOrder(ui->weightSpinBox, ui->phoneEdit);
    setTabOrder(ui->phoneEdit, ui->saveButton);
    setTabOrder(ui->saveButton, ui->cancelButton);

    ui->nameEdit->setFocus();
}

PatientEditDialog::~PatientEditDialog()
{
    delete ui;
}

void PatientEditDialog::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));

    // 表单标签左对齐、统一宽度
    const QList<QLabel *> labels = { ui->idLabel, ui->nameLabel, ui->idCardLabel,
                                     ui->genderLabel, ui->birthdayLabel,
                                     ui->heightLabel, ui->weightLabel, ui->phoneLabel };
    for (QLabel *label : labels) {
        label->setObjectName(QStringLiteral("formLabel"));
        label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    }

    // 输入框统一等宽
    const int editWidth = 260;
    ui->idEdit->setMinimumWidth(editWidth);
    ui->nameEdit->setMinimumWidth(editWidth);
    ui->idCardEdit->setMinimumWidth(editWidth);
    ui->genderComboBox->setMinimumWidth(editWidth);
    ui->birthdayEdit->setMinimumWidth(editWidth);
    ui->heightSpinBox->setMinimumWidth(editWidth);
    ui->weightSpinBox->setMinimumWidth(editWidth);
    ui->phoneEdit->setMinimumWidth(editWidth);

    // 保存按钮为主强调按钮
    ui->saveButton->setStyleSheet(AppStyle::primaryButtonStyle());

    // 日期格式统一 yyyy/MM/dd
    ui->birthdayEdit->setDisplayFormat(QStringLiteral("yyyy/MM/dd"));
    ui->birthdayEdit->setCalendarPopup(true);
}

void PatientEditDialog::clearForm()
{
    ui->idEdit->setText(QStringLiteral("保存后自动生成"));
    ui->nameEdit->clear();
    ui->idCardEdit->clear();
    ui->genderComboBox->setCurrentIndex(0);
    ui->birthdayEdit->setDate(QDate(2000, 1, 1));
    ui->heightSpinBox->setValue(170.0);
    ui->weightSpinBox->setValue(60.0);
    ui->phoneEdit->clear();
    clearInvalidMarks();
}

void PatientEditDialog::setPatientId(int id)
{
    m_patientId = id;
    fillForm(id);
}

void PatientEditDialog::fillForm(int id)
{
    PatientData data;
    QString err;
    if (!m_viewModel->patientById(id, &data, &err)) {
        showWarning(QStringLiteral("提示"), err);
        return;
    }

    ui->idEdit->setText(QString::number(data.id));
    ui->nameEdit->setText(data.name);
    ui->idCardEdit->setText(data.idCard);

    const int genderIndex = ui->genderComboBox->findText(data.gender);
    ui->genderComboBox->setCurrentIndex(genderIndex >= 0 ? genderIndex : 0);

    // 日期统一按 yyyy/MM/dd 解析，解析失败回退默认值
    QDate date = QDate::fromString(data.birthday, QStringLiteral("yyyy/MM/dd"));
    if (!date.isValid()) {
        date = QDate(2000, 1, 1);
    }
    ui->birthdayEdit->setDate(date);

    ui->heightSpinBox->setValue(data.height);
    ui->weightSpinBox->setValue(data.weight);
    ui->phoneEdit->setText(data.phone);

    clearInvalidMarks();
}

void PatientEditDialog::markInvalid(const QString &field)
{
    clearInvalidMarks();
    if (field == QStringLiteral("name")) {
        ui->nameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->nameEdit->setFocus();
    } else if (field == QStringLiteral("idCard")) {
        ui->idCardEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->idCardEdit->setFocus();
    } else if (field == QStringLiteral("phone")) {
        ui->phoneEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->phoneEdit->setFocus();
    }
}

void PatientEditDialog::clearInvalidMarks()
{
    ui->nameEdit->setStyleSheet(AppStyle::normalInputStyle());
    ui->idCardEdit->setStyleSheet(AppStyle::normalInputStyle());
    ui->phoneEdit->setStyleSheet(AppStyle::normalInputStyle());
}

void PatientEditDialog::onSaveClicked()
{
    clearInvalidMarks();

    // 收集表单数据
    PatientData data;
    data.id       = (m_mode == EditMode) ? m_patientId : -1;
    data.name     = ui->nameEdit->text().trimmed();
    data.idCard   = ui->idCardEdit->text().trimmed();
    data.gender   = ui->genderComboBox->currentText();
    data.birthday = ui->birthdayEdit->date().toString(QStringLiteral("yyyy/MM/dd"));
    data.height   = ui->heightSpinBox->value();
    data.weight   = ui->weightSpinBox->value();
    data.phone    = ui->phoneEdit->text().trimmed();

    QString err;
    QString invalidField;
    bool ok = false;

    if (m_mode == AddMode) {
        ok = m_viewModel->addPatient(data, &err, &invalidField);
    } else {
        ok = m_viewModel->updatePatient(data, &err, &invalidField);
    }

    if (!ok) {
        // 校验失败：弹窗提示 + 输入框标红，对话框保持打开
        markInvalid(invalidField);
        showWarning(QStringLiteral("保存失败"), err);
        return;
    }

    accept();   // 保存成功才关闭对话框
}

void PatientEditDialog::onCancelClicked()
{
    reject();
}

void PatientEditDialog::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}
