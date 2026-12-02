#include "model/doctormodel.h"
#include "model/databasemanager.h"

#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

DoctorModel::DoctorModel()
{
}

QList<DoctorData> DoctorModel::queryAll(QString *errorMsg)
{
    QList<DoctorData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    if (!query.exec(QStringLiteral(
            "SELECT id, name, department_id, title, phone FROM doctor ORDER BY id ASC"))) {
        m_lastError = QStringLiteral("查询医生失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }
    while (query.next()) {
        DoctorData d;
        d.id           = query.value(0).toInt();
        d.name         = query.value(1).toString();
        d.departmentId = query.value(2).toInt();
        d.title        = query.value(3).toString();
        d.phone        = query.value(4).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

QList<DoctorData> DoctorModel::searchByName(const QString &keyword, QString *errorMsg)
{
    QList<DoctorData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "SELECT id, name, department_id, title, phone FROM doctor "
        "WHERE name LIKE ? ORDER BY id ASC"));
    query.addBindValue(QStringLiteral("%") + keyword + QStringLiteral("%"));
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询医生失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }
    while (query.next()) {
        DoctorData d;
        d.id           = query.value(0).toInt();
        d.name         = query.value(1).toString();
        d.departmentId = query.value(2).toInt();
        d.title        = query.value(3).toString();
        d.phone        = query.value(4).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

bool DoctorModel::queryById(int id, DoctorData *out, QString *errorMsg)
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
        "SELECT id, name, department_id, title, phone FROM doctor WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询医生失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    if (!query.next()) {
        m_lastError = QStringLiteral("未找到该医生");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    out->id           = query.value(0).toInt();
    out->name         = query.value(1).toString();
    out->departmentId = query.value(2).toInt();
    out->title        = query.value(3).toString();
    out->phone        = query.value(4).toString();
    query.finish();
    return true;
}

int DoctorModel::insertDoctor(const DoctorData &data, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "INSERT INTO doctor (name, department_id, title, phone) VALUES (?, ?, ?, ?)"));
    query.addBindValue(data.name);
    query.addBindValue(data.departmentId);
    query.addBindValue(data.title);
    query.addBindValue(data.phone);
    if (!query.exec()) {
        m_lastError = QStringLiteral("新增医生失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }
    int newId = query.lastInsertId().toInt();
    query.finish();
    return newId;
}

bool DoctorModel::updateDoctor(const DoctorData &data, QString *errorMsg)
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
        "UPDATE doctor SET name = ?, department_id = ?, title = ?, phone = ? WHERE id = ?"));
    query.addBindValue(data.name);
    query.addBindValue(data.departmentId);
    query.addBindValue(data.title);
    query.addBindValue(data.phone);
    query.addBindValue(data.id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("修改医生失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

bool DoctorModel::deleteDoctor(int id, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral("DELETE FROM doctor WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("删除医生失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

bool DoctorModel::validate(const DoctorData &data, QString *errorMsg, QString *invalidField)
{
    if (invalidField) invalidField->clear();

    if (data.name.trimmed().isEmpty()) {
        if (errorMsg) *errorMsg = QStringLiteral("姓名不能为空");
        if (invalidField) *invalidField = QStringLiteral("name");
        return false;
    }

    QRegularExpression phoneRe(QStringLiteral("^[0-9]{11}$"));
    if (!phoneRe.match(data.phone.trimmed()).hasMatch()) {
        if (errorMsg) *errorMsg = QStringLiteral("手机号格式不正确（应为 11 位数字）");
        if (invalidField) *invalidField = QStringLiteral("phone");
        return false;
    }
    return true;
}
