#ifndef USERMODEL_H
#define USERMODEL_H

/*
 * ============================ Model 层 ============================
 * UserModel —— 用户表（user）数据访问
 * ------------------------------------------------------------------
 * 只负责 SQL 执行与数据校验，不包含任何界面控件。
 * ==================================================================
 */

#include <QString>

class UserModel
{
public:
    UserModel();

    // 校验账号密码，成功返回 true
    bool checkLogin(const QString &username, const QString &password, QString *errorMsg = nullptr);

    // 注册新用户；用户名重复返回 false 并给出提示
    bool registerUser(const QString &username, const QString &password, QString *errorMsg = nullptr);

    // 用户名是否已存在
    bool usernameExists(const QString &username);

    // 最近一次错误信息
    QString lastError() const { return m_lastError; }

private:
    QString m_lastError;
};

#endif // USERMODEL_H
