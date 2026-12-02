#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

/*
 * ============================= View 层 =============================
 * LoginDialog —— 登录窗口
 * ------------------------------------------------------------------
 * 只负责界面展示、收集输入、弹窗提示；
 * 登录校验与注册逻辑全部交给 UserModel（Model 层）执行。
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class LoginDialog;
}

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog() override;

    // 登录成功后记录的用户名
    QString loginUserName() const;

private slots:
    void onLoginClicked();      // 登录
    void onRegisterClicked();   // 注册
    void onTogglePassword();    // 显示 / 隐藏密码

private:
    void setupUiStyle();        // 样式与交互初始化
    void showWarning(const QString &title, const QString &text);

    Ui::LoginDialog *ui;
    QString m_loginUserName;
};

#endif // LOGINDIALOG_H
