#include "model/operlogmodel.h"
#include "model/databasemanager.h"

#include <QDateTime>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

OperLogModel::OperLogModel()
{
}

bool OperLogModel::addLog(const QString &opUser, const QString &opType,
                          const QString &opContent, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "INSERT INTO oper_log (op_user, op_time, op_type, op_content) VALUES (?, ?, ?, ?)"));
    query.addBindValue(opUser);
    query.addBindValue(QDateTime::currentDateTime().toString(QStringLiteral("yyyy/MM/dd hh:mm:ss")));
    query.addBindValue(opType);
    query.addBindValue(opContent);
    if (!query.exec()) {
        m_lastError = QStringLiteral("写入操作日志失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

QList<OperLogData> OperLogModel::queryAll(QString *errorMsg)
{
    QList<OperLogData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    if (!query.exec(QStringLiteral(
            "SELECT id, op_user, op_time, op_type, op_content FROM oper_log ORDER BY id DESC"))) {
        m_lastError = QStringLiteral("查询操作日志失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }
    while (query.next()) {
        OperLogData d;
        d.id        = query.value(0).toInt();
        d.opUser    = query.value(1).toString();
        d.opTime    = query.value(2).toString();
        d.opType    = query.value(3).toString();
        d.opContent = query.value(4).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

bool OperLogModel::clearAll(QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    if (!query.exec(QStringLiteral("DELETE FROM oper_log"))) {
        m_lastError = QStringLiteral("清空操作日志失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

QList<OperLogData> OperLogModel::search(const QString &keyword, QString *errorMsg)
{
    QList<OperLogData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "SELECT id, op_user, op_time, op_type, op_content FROM oper_log "
        "WHERE op_user LIKE ? OR op_type LIKE ? OR op_content LIKE ? ORDER BY id DESC"));
    const QString like = QStringLiteral("%") + keyword + QStringLiteral("%");
    query.addBindValue(like);
    query.addBindValue(like);
    query.addBindValue(like);
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询操作日志失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }
    while (query.next()) {
        OperLogData d;
        d.id        = query.value(0).toInt();
        d.opUser    = query.value(1).toString();
        d.opTime    = query.value(2).toString();
        d.opType    = query.value(3).toString();
        d.opContent = query.value(4).toString();
        list.append(d);
    }
    query.finish();
    return list;
}
