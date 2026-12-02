#include "view/registerdialog.h"
#include "ui_registerdialog.h"

#include "common/appstyle.h"
#include "model/usermodel.h"

#include <QMessageBox>

RegisterDialog::RegisterDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::RegisterDialog)
{
    ui->setupUi(this);

    // 固定窗口大小，避免布局被拉伸变形
    setFixedSize(420, 340);
    setWindowTitle(QStringLiteral("注册"));

    // 去掉标题栏右上角的“?”上下文帮助按钮，保留关闭按钮
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    setupUiStyle();

    connect(ui->registerButton, &QPushButton::clicked, this, &RegisterDialog::onRegisterClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &RegisterDialog::onCancelClicked);

    // 回车直接提交注册
    connect(ui->userNameEdit, &QLineEdit::returnPressed, this, &RegisterDialog::onRegisterClicked);
    connect(ui->passwordEdit, &QLineEdit::returnPressed, this, &RegisterDialog::onRegisterClicked);
    connect(ui->confirmEdit, &QLineEdit::returnPressed, this, &RegisterDialog::onRegisterClicked);

    // Tab 跳转顺序：用户名 → 密码 → 确认密码 → 注册 → 取消
    setTabOrder(ui->userNameEdit, ui->passwordEdit);
    setTabOrder(ui->passwordEdit, ui->confirmEdit);
    setTabOrder(ui->confirmEdit, ui->registerButton);
    setTabOrder(ui->registerButton, ui->cancelButton);

    ui->userNameEdit->setFocus();
}

RegisterDialog::~RegisterDialog()
{
    delete ui;
}

void RegisterDialog::setupUiStyle()
{
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->subTitleLabel->setObjectName(QStringLiteral("subTitleLabel"));

    // 注册按钮为主强调按钮，取消按钮为普通按钮
    ui->registerButton->setStyleSheet(AppStyle::primaryButtonStyle());

    ui->userNameEdit->setMinimumWidth(220);
    ui->passwordEdit->setMinimumWidth(220);
    ui->confirmEdit->setMinimumWidth(220);
}

void RegisterDialog::onRegisterClicked()
{
    const QString userName = ui->userNameEdit->text().trimmed();
    const QString password = ui->passwordEdit->text();
    const QString confirm  = ui->confirmEdit->text();

    // 输入框恢复默认样式
    ui->userNameEdit->setStyleSheet(AppStyle::normalInputStyle());
    ui->passwordEdit->setStyleSheet(AppStyle::normalInputStyle());
    ui->confirmEdit->setStyleSheet(AppStyle::normalInputStyle());

    if (userName.isEmpty()) {
        ui->userNameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("请输入要注册的用户名"));
        ui->userNameEdit->setFocus();
        return;
    }
    if (userName.length() < 3 || userName.length() > 20) {
        ui->userNameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("用户名长度需为 3-20 位"));
        ui->userNameEdit->setFocus();
        return;
    }
    if (password.isEmpty()) {
        ui->passwordEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("请输入要注册的密码"));
        ui->passwordEdit->setFocus();
        return;
    }
    if (password.length() < 6) {
        ui->passwordEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("密码长度不能少于 6 位"));
        ui->passwordEdit->setFocus();
        return;
    }
    if (password != confirm) {
        ui->confirmEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("两次输入的密码不一致"));
        ui->confirmEdit->setFocus();
        return;
    }

    // 交给 Model 层写库（用户名重复会返回 false）
    UserModel userModel;
    QString err;
    if (!userModel.registerUser(userName, password, &err)) {
        ui->userNameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("注册失败"), err);
        return;
    }

    m_registeredUserName = userName;

    QMessageBox box(QMessageBox::Information, QStringLiteral("注册成功"),
                    QStringLiteral("账号 %1 注册成功，请使用新账号登录").arg(userName),
                    QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();

    accept();   // 注册完成，关闭注册窗口，返回登录窗口
}

void RegisterDialog::onCancelClicked()
{
    reject();   // 关闭注册窗口，返回登录窗口
}

void RegisterDialog::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}

QString RegisterDialog::registeredUserName() const
{
    return m_registeredUserName;
}
