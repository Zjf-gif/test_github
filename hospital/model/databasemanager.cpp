#include "model/databasemanager.h"

#include <QCoreApplication>
#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

namespace {
const char *kConnectionName = "hospital_main_connection";
const char *kDatabaseFile   = "hospital.db";
}

DatabaseManager &DatabaseManager::instance()
{
    static DatabaseManager manager;
    return manager;
}

DatabaseManager::DatabaseManager()
    : m_connectionName(QString::fromLatin1(kConnectionName))
    , m_opened(false)
{
    // 数据库文件放在可执行文件同级目录，便于查看与备份
    m_databasePath = QDir(QCoreApplication::applicationDirPath())
                         .absoluteFilePath(QString::fromLatin1(kDatabaseFile));
}

DatabaseManager::~DatabaseManager()
{
    close();
}

bool DatabaseManager::init()
{
    m_errorString.clear();

    // 1. 已存在连接则复用，避免重复 addDatabase 造成连接泄漏
    if (QSqlDatabase::contains(m_connectionName)) {
        QSqlDatabase db = QSqlDatabase::database(m_connectionName, false);
        if (db.isOpen()) {
            m_opened = true;
            return true;
        }
    }

    // 2. 添加 SQLite 驱动（Qt5.15.2 自带 QSQLITE 驱动，无需额外编译）
    QSqlDatabase db;
    if (QSqlDatabase::contains(m_connectionName)) {
        db = QSqlDatabase::database(m_connectionName, false);
    } else {
        db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), m_connectionName);
    }
    db.setDatabaseName(m_databasePath);

    // 3. 打开数据库（文件不存在时 SQLite 会自动创建）
    if (!db.open()) {
        m_errorString = QStringLiteral("数据库打开失败：%1").arg(db.lastError().text());
        m_opened = false;
        return false;
    }
    m_opened = true;

    // 4. 建表 + 初始化数据
    if (!createTables()) {
        return false;
    }
    if (!initDefaultData()) {
        return false;
    }
    return true;
}

bool DatabaseManager::createTables()
{
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        m_errorString = QStringLiteral("数据库未打开，无法建表");
        return false;
    }

    QStringList sqlList;
    // 表1：用户表
    sqlList << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS user ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  username TEXT UNIQUE NOT NULL,"
        "  password TEXT NOT NULL"
        ")");
    // 表2：患者表
    sqlList << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS patient ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL,"
        "  id_card TEXT UNIQUE NOT NULL,"
        "  gender TEXT,"
        "  birthday TEXT,"
        "  height REAL,"
        "  weight REAL,"
        "  phone TEXT"
        ")");
    // 表3：医生表
    sqlList << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS doctor ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  name TEXT NOT NULL,"
        "  department_id INTEGER,"
        "  title TEXT,"
        "  phone TEXT"
        ")");
    // 表4：科室表
    sqlList << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS department ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  dept_name TEXT UNIQUE NOT NULL,"
        "  dept_desc TEXT"
        ")");
    // 表5：操作日志表
    sqlList << QStringLiteral(
        "CREATE TABLE IF NOT EXISTS oper_log ("
        "  id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "  op_user TEXT,"
        "  op_time TEXT,"
        "  op_type TEXT,"
        "  op_content TEXT"
        ")");

    for (const QString &sql : sqlList) {
        QSqlQuery query(db);
        if (!query.exec(sql)) {
            m_errorString = QStringLiteral("建表失败：%1").arg(query.lastError().text());
            return false;
        }
    }
    return true;
}

bool DatabaseManager::initDefaultData()
{
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        m_errorString = QStringLiteral("数据库未打开，无法初始化数据");
        return false;
    }

    // 管理员账号：不存在才插入，避免重复插入触发 UNIQUE 冲突
    // 账号 123456 / 密码 123456
    if (!ensureUser(QStringLiteral("123456"), QStringLiteral("123456"))) {
        return false;
    }
    return true;
}

bool DatabaseManager::ensureUser(const QString &username, const QString &password)
{
    QSqlDatabase db = database();
    if (!db.isOpen()) {
        m_errorString = QStringLiteral("数据库未打开，无法初始化账号");
        return false;
    }

    QSqlQuery check(db);
    check.prepare(QStringLiteral("SELECT COUNT(*) FROM user WHERE username = ?"));
    check.addBindValue(username);
    if (!check.exec()) {
        m_errorString = QStringLiteral("查询账号 %1 失败：%2")
                            .arg(username, check.lastError().text());
        return false;
    }
    int count = 0;
    if (check.next()) {
        count = check.value(0).toInt();
    }
    check.finish();

    if (count > 0) {
        return true;
    }

    QSqlQuery insert(db);
    insert.prepare(QStringLiteral("INSERT INTO user (username, password) VALUES (?, ?)"));
    insert.addBindValue(username);
    insert.addBindValue(password);
    if (!insert.exec()) {
        m_errorString = QStringLiteral("初始化账号 %1 失败：%2")
                            .arg(username, insert.lastError().text());
        return false;
    }
    return true;
}

QSqlDatabase DatabaseManager::database() const
{
    if (QSqlDatabase::contains(m_connectionName)) {
        return QSqlDatabase::database(m_connectionName, false);
    }
    return QSqlDatabase();
}

QString DatabaseManager::databasePath() const
{
    return m_databasePath;
}

QString DatabaseManager::errorString() const
{
    return m_errorString;
}

void DatabaseManager::close()
{
    if (QSqlDatabase::contains(m_connectionName)) {
        {
            QSqlDatabase db = QSqlDatabase::database(m_connectionName, false);
            if (db.isOpen()) {
                db.close();
            }
        }
        // 先让局部 db 析构，再移除连接，避免 Qt5 警告
        QSqlDatabase::removeDatabase(m_connectionName);
    }
    m_opened = false;
}
