#include "model/patientmodel.h"
#include "model/databasemanager.h"

#include <QRegularExpression>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

PatientModel::PatientModel()
{
}

QList<PatientData> PatientModel::queryAll(QString *errorMsg)
{
    QList<PatientData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    if (!query.exec(QStringLiteral(
            "SELECT id, name, id_card, gender, birthday, height, weight, phone "
            "FROM patient ORDER BY id ASC"))) {
        m_lastError = QStringLiteral("查询患者失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    while (query.next()) {
        PatientData d;
        d.id       = query.value(0).toInt();
        d.name     = query.value(1).toString();
        d.idCard   = query.value(2).toString();
        d.gender   = query.value(3).toString();
        d.birthday = query.value(4).toString();
        d.height   = query.value(5).toDouble();
        d.weight   = query.value(6).toDouble();
        d.phone    = query.value(7).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

QList<PatientData> PatientModel::searchByName(const QString &keyword, QString *errorMsg)
{
    QList<PatientData> list;
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "SELECT id, name, id_card, gender, birthday, height, weight, phone "
        "FROM patient WHERE name LIKE ? ORDER BY id ASC"));
    query.addBindValue(QStringLiteral("%") + keyword + QStringLiteral("%"));
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询患者失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return list;
    }

    while (query.next()) {
        PatientData d;
        d.id       = query.value(0).toInt();
        d.name     = query.value(1).toString();
        d.idCard   = query.value(2).toString();
        d.gender   = query.value(3).toString();
        d.birthday = query.value(4).toString();
        d.height   = query.value(5).toDouble();
        d.weight   = query.value(6).toDouble();
        d.phone    = query.value(7).toString();
        list.append(d);
    }
    query.finish();
    return list;
}

bool PatientModel::queryById(int id, PatientData *out, QString *errorMsg)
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
        "SELECT id, name, id_card, gender, birthday, height, weight, phone "
        "FROM patient WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("查询患者失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    if (!query.next()) {
        m_lastError = QStringLiteral("未找到该患者");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    out->id       = query.value(0).toInt();
    out->name     = query.value(1).toString();
    out->idCard   = query.value(2).toString();
    out->gender   = query.value(3).toString();
    out->birthday = query.value(4).toString();
    out->height   = query.value(5).toDouble();
    out->weight   = query.value(6).toDouble();
    out->phone    = query.value(7).toString();
    query.finish();
    return true;
}

bool PatientModel::idCardExists(const QString &idCard, int excludeId)
{
    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        return false;
    }
    QSqlQuery query(db);
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM patient WHERE id_card = ? AND id <> ?"));
    query.addBindValue(idCard);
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

int PatientModel::insertPatient(const PatientData &data, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }

    // 提前校验唯一约束，避免数据库抛异常
    if (idCardExists(data.idCard, -1)) {
        m_lastError = QStringLiteral("该信息已存在：身份证号重复");
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "INSERT INTO patient (name, id_card, gender, birthday, height, weight, phone) "
        "VALUES (?, ?, ?, ?, ?, ?, ?)"));
    query.addBindValue(data.name);
    query.addBindValue(data.idCard);
    query.addBindValue(data.gender);
    query.addBindValue(data.birthday);
    query.addBindValue(data.height);
    query.addBindValue(data.weight);
    query.addBindValue(data.phone);
    if (!query.exec()) {
        m_lastError = QStringLiteral("新增患者失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return -1;
    }
    int newId = query.lastInsertId().toInt();
    query.finish();
    return newId;
}

bool PatientModel::updatePatient(const PatientData &data, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    if (idCardExists(data.idCard, data.id)) {
        m_lastError = QStringLiteral("该信息已存在：身份证号重复");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral(
        "UPDATE patient SET name = ?, id_card = ?, gender = ?, birthday = ?, "
        "height = ?, weight = ?, phone = ? WHERE id = ?"));
    query.addBindValue(data.name);
    query.addBindValue(data.idCard);
    query.addBindValue(data.gender);
    query.addBindValue(data.birthday);
    query.addBindValue(data.height);
    query.addBindValue(data.weight);
    query.addBindValue(data.phone);
    query.addBindValue(data.id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("修改患者失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

bool PatientModel::deletePatient(int id, QString *errorMsg)
{
    m_lastError.clear();

    QSqlDatabase db = DatabaseManager::instance().database();
    if (!db.isOpen()) {
        m_lastError = QStringLiteral("数据库未打开");
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }

    QSqlQuery query(db);
    query.prepare(QStringLiteral("DELETE FROM patient WHERE id = ?"));
    query.addBindValue(id);
    if (!query.exec()) {
        m_lastError = QStringLiteral("删除患者失败：%1").arg(query.lastError().text());
        if (errorMsg) *errorMsg = m_lastError;
        return false;
    }
    query.finish();
    return true;
}

bool PatientModel::validate(const PatientData &data, QString *errorMsg, QString *invalidField)
{
    if (invalidField) invalidField->clear();

    // 姓名非空
    if (data.name.trimmed().isEmpty()) {
        if (errorMsg) *errorMsg = QStringLiteral("姓名不能为空");
        if (invalidField) *invalidField = QStringLiteral("name");
        return false;
    }

    // 身份证 18 位格式校验（17 位数字 + 1 位数字或 X）
    QRegularExpression idRe(QStringLiteral("^[0-9]{17}[0-9Xx]$"));
    if (!idRe.match(data.idCard.trimmed()).hasMatch()) {
        if (errorMsg) *errorMsg = QStringLiteral("身份证号格式不正确（应为 18 位）");
        if (invalidField) *invalidField = QStringLiteral("idCard");
        return false;
    }

    // 手机号 11 位数字校验
    QRegularExpression phoneRe(QStringLiteral("^[0-9]{11}$"));
    if (!phoneRe.match(data.phone.trimmed()).hasMatch()) {
        if (errorMsg) *errorMsg = QStringLiteral("手机号格式不正确（应为 11 位数字）");
        if (invalidField) *invalidField = QStringLiteral("phone");
        return false;
    }

    return true;
}
