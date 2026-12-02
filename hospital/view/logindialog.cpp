#include "view/logindialog.h"
#include "ui_logindialog.h"

#include "common/appstyle.h"
#include "model/usermodel.h"
#include "view/registerdialog.h"
#include "viewmodel/logviewmodel.h"

#include <QMessageBox>

LoginDialog::LoginDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    // 固定窗口大小，避免布局被拉伸变形
    setFixedSize(420, 420);
    setWindowTitle(QStringLiteral("登录"));

    setupUiStyle();

    // Qt5 新式信号槽语法
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginDialog::onLoginClicked);
    connect(ui->registerButton, &QPushButton::clicked, this, &LoginDialog::onRegisterClicked);
    connect(ui->showPasswordButton, &QPushButton::toggled, this, &LoginDialog::onTogglePassword);

    // 回车直接登录
    connect(ui->passwordEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);
    connect(ui->userNameEdit, &QLineEdit::returnPressed, this, &LoginDialog::onLoginClicked);

    // Tab 跳转顺序：用户名 → 密码 → 显示密码 → 注册 → 登录
    setTabOrder(ui->userNameEdit, ui->passwordEdit);
    setTabOrder(ui->passwordEdit, ui->showPasswordButton);
    setTabOrder(ui->showPasswordButton, ui->registerButton);
    setTabOrder(ui->registerButton, ui->loginButton);

    ui->userNameEdit->setFocus();
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::setupUiStyle()
{
    // 标题加大加粗
    ui->titleLabel->setObjectName(QStringLiteral("titleLabel"));
    ui->subTitleLabel->setObjectName(QStringLiteral("subTitleLabel"));

    // 登录按钮为主强调按钮
    ui->loginButton->setStyleSheet(AppStyle::primaryButtonStyle());

    // 密码显示 / 隐藏按钮
    ui->showPasswordButton->setStyleSheet(QStringLiteral(
        "QPushButton {"
        "  background-color: #FFFFFF;"
        "  border: 1px solid #D8DCE2;"
        "  border-radius: 6px;"
        "  color: #5A6270;"
        "  font-size: 12px;"
        "  padding: 0px;"
        "}"
        "QPushButton:hover { background-color: #EDF2F9; border: 1px solid #A9C0DE; }"
        "QPushButton:checked { background-color: #E4EDF8; border: 1px solid #8FAED4; color: #2F5C93; }"
    ));

    // 开发者信息灰色居中
    ui->developerLabel->setStyleSheet(AppStyle::developerLabelStyle());

    // 输入框统一宽度
    ui->userNameEdit->setMinimumWidth(220);
    ui->passwordEdit->setMinimumWidth(170);
}

void LoginDialog::onTogglePassword()
{
    const bool show = ui->showPasswordButton->isChecked();
    ui->passwordEdit->setEchoMode(show ? QLineEdit::Normal : QLineEdit::Password);
    ui->showPasswordButton->setText(show ? QStringLiteral("隐藏") : QStringLiteral("显示"));
}

void LoginDialog::onLoginClicked()
{
    const QString userName = ui->userNameEdit->text().trimmed();
    const QString password = ui->passwordEdit->text();

    // 输入框恢复默认样式
    ui->userNameEdit->setStyleSheet(AppStyle::normalInputStyle());
    ui->passwordEdit->setStyleSheet(AppStyle::normalInputStyle());

    if (userName.isEmpty()) {
        ui->userNameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("请输入用户名"));
        ui->userNameEdit->setFocus();
        return;
    }
    if (password.isEmpty()) {
        ui->passwordEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("提示"), QStringLiteral("请输入密码"));
        ui->passwordEdit->setFocus();
        return;
    }

    // 交给 Model 层校验
    UserModel userModel;
    QString err;
    if (!userModel.checkLogin(userName, password, &err)) {
        ui->userNameEdit->setStyleSheet(AppStyle::invalidInputStyle());
        ui->passwordEdit->setStyleSheet(AppStyle::invalidInputStyle());
        showWarning(QStringLiteral("登录失败"), err);
        return;
    }

    m_loginUserName = userName;
    LogViewModel::instance().setCurrentUser(userName);
    LogViewModel::instance().log(QStringLiteral("登录"),
                                 QStringLiteral("用户 %1 登录系统").arg(userName));

    accept();   // 登录成功，关闭登录窗口
}

void LoginDialog::onRegisterClicked()
{
    // 打开注册窗口（模态）：注册完成或用户关闭注册窗口后，才回到登录窗口
    RegisterDialog dlg(this);
    dlg.exec();

    // 注册成功时把新账号回填到用户名输入框，方便直接登录
    const QString registered = dlg.registeredUserName();
    if (!registered.isEmpty()) {
        ui->userNameEdit->setText(registered);
        ui->passwordEdit->clear();
        ui->passwordEdit->setFocus();
    }
}

void LoginDialog::showWarning(const QString &title, const QString &text)
{
    QMessageBox box(QMessageBox::Warning, title, text, QMessageBox::Ok, this);
    box.setButtonText(QMessageBox::Ok, QStringLiteral("确定"));
    box.exec();
}

QString LoginDialog::loginUserName() const
{
    return m_loginUserName;
}
