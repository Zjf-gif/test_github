#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H

/*
 * ============================= View 层 =============================
 * RegisterDialog —— 注册窗口
 * ------------------------------------------------------------------
 * 由登录窗口的“注册”按钮以模态方式打开；
 * 注册成功或用户关闭窗口后，控制权回到登录窗口。
 * 注册校验与写库全部交给 UserModel（Model 层）执行。
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class RegisterDialog;
}

class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget *parent = nullptr);
    ~RegisterDialog() override;

    // 注册成功后记录的用户名（未注册成功时为空）
    QString registeredUserName() const;

private slots:
    void onRegisterClicked();   // 提交注册
    void onCancelClicked();     // 取消并关闭

private:
    void setupUiStyle();        // 样式与交互初始化
    void showWarning(const QString &title, const QString &text);

    Ui::RegisterDialog *ui;
    QString m_registeredUserName;
};

#endif // REGISTERDIALOG_H
