#include "model/departmentmodel.h"
#include "model/databasemanager.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

DepartmentModel::DepartmentModel()
{
}

QList<DepartmentData> DepartmentModel::queryAll(QString *errorMsg)
{
    QList<DepartmentData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    if (!query.exec(QStringLiteral(
            "SELECT id, dept_name, dept_desc FROM department ORDER BY id ASC"))) {
        m_lastError = QStringLiteral("查询科室失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }
    while (query.next()) {
        DepartmentData d;
        d.id       = query.value(0).toInt();
        d.deptName = query.value(1).toString();
        d.deptDesc = query.value(2).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

QList<DepartmentData> DepartmentModel::searchByName(const QString &keyword, QString *errorMsg)
{
    QList<DepartmentData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "SELECT id, dept_name, dept_desc FROM department WHERE dept_name LIKE ? ORDER BY id ASC"));
    query.addBindValue(QStringLiteral("%") + keyword + QStringLiteral("%"));
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询科室失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }
    while (query.next()) {
        DepartmentData d;
        d.id       = query.value(0).toInt();
        d.deptName = query.value(1).toString();
        d.deptDesc = query.value(2).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

bool DepartmentModel::queryById(int id, DepartmentData *out, QString *errorMsg)
{
    m_lastError.clear();
    if (!out) {
        return false;
    }

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "SELECT id, dept_name, dept_desc FROM department WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询科室失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    if (!query.next()) {
        m_lastError = QStringLiteral("未找到该科室");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    out->id       = query.value(0).toInt();
    out->deptName = query.value(1).toString();
    out->deptDesc = query.value(2).toString();
    query.finish();
    return true;
}

bool DepartmentModel::deptNameExists(const QString &deptName, int excludeId)
{
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM department WHERE dept_name = ? AND id <> ?"));
    query.addBindValue(deptName);
    query.addBindValue(excludeId);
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

int DepartmentModel::insertDepartment(const DepartmentData &data, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }

    // 提前校验唯一约束
    if (deptNameExists(data.deptName, -1)) {
        m_lastError = QStringLiteral("该信息已存在：科室名称重复");
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral("INSERT INTO department (dept_name, dept_desc) VALUES (?, ?)"));
    query.addBindValue(data.deptName);
    query.addBindValue(data.deptDesc);
    if (!query.exec()) {
        m_lastError = QStringLiteral("新增科室失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }
    int newId = query.lastInsertId().toInt();
    query.finish();
    return newId;
}

bool DepartmentModel::updateDepartment(const DepartmentData &data, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    if (deptNameExists(data.deptName, data.id)) {
        m_lastError = QStringLiteral("该信息已存在：科室名称重复");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "UPDATE department SET dept_name = ?, dept_desc = ? WHERE id = ?"));
    query.addBindValue(data.deptName);
    query.addBindValue(data.deptDesc);
    query.addBindValue(data.id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("修改科室失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

bool DepartmentModel::deleteDepartment(int id, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral("DELETE FROM department WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("删除科室失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

bool DepartmentModel::validate(const DepartmentData &data, QString *errorMsg, QString *invalidField)
{
    if (invalidField) invalidField->clear();

    if (data.deptName.trimmed().isEmpty()) {
        if (errorMsg) *errorMsg = QStringLiteral("科室名称不能为空");
        if (invalidField) *invalidField = QStringLiteral("deptName");
        return false;
    }
    return true;
}
