#include "model/usermodel.h"
#include "model/databasemanager.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

UserModel::UserModel()
{
}

bool UserModel::checkLogin(const QString &username, const QString &password, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM user WHERE username = ? AND password = ?"));
    query.addBindValue(username);
    query.addBindValue(password);
    if (!query.exec()) {
        m_lastError = QStringLiteral("登录查询失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    int count = 0;
    if (query.next()) {
        count = query.value(0).toInt();
    }
    query.finish();

    if (count <= 0) {
        m_lastError = QStringLiteral("用户名或密码错误");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    return true;
}

bool UserModel::usernameExists(const QString &username)
{
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM user WHERE username = ?"));
    query.addBindValue(username);
    if (!query.exec()) {
        return false;
    }
    int count = 0;
    if (query.next()) {
        count = query.value(0).toInt();
    }
    query.finish();
    return count > 0;
}

bool UserModel::registerUser(const QString &username, const QString &password, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    // 提前校验唯一约束，避免数据库抛异常
    if (usernameExists(username)) {
        m_lastError = QStringLiteral("该信息已存在：用户名已被注册");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral("INSERT INTO user (username, password) VALUES (?, ?)"));
    query.addBindValue(username);
    query.addBindValue(password);
    if (!query.exec()) {
        // 捕获唯一约束冲突
        m_lastError = QStringLiteral("注册失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    return true;
}
