#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

/*
 * ============================ Model 层 ============================
 * DatabaseManager —— 数据库连接管理（单例）
 * ------------------------------------------------------------------
 * 职责：
 *   1. 打开 / 关闭 SQLite 数据库（hospital.db）
 *   2. 程序启动时自动检测库文件，不存在则自动创建
 *   3. 自动建表（user / patient / doctor / department / oper_log）
 *   4. 插入初始管理员账号 123456 / 123456
 *   5. 提供统一的 QSqlDatabase 句柄给各 Model 使用
 *
 * 注意（规避 Qt5 QtSQL BUG）：
 *   - 本项目所有数据库操作都在主线程执行，不开启数据库子线程；
 *   - 连接名固定，避免重复 addDatabase 造成连接泄漏；
 *   - 每个 Model 内部使用局部 QSqlQuery，用完即析构释放。
 * ==================================================================
 */

#include <QSqlDatabase>
#include <QString>

class DatabaseManager
{
public:
    // 获取单例
    static DatabaseManager &instance();

    // 初始化数据库：打开连接 + 建表 + 初始化数据
    // 成功返回 true；失败返回 false，errorString() 给出原因
    bool init();

    // 获取数据库连接（供各 Model 使用）
    QSqlDatabase database() const;

    // 数据库文件完整路径
    QString databasePath() const;

    // 最近一次错误信息
    QString errorString() const;

    // 关闭数据库连接
    void close();

private:
    DatabaseManager();
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager &) = delete;
    DatabaseManager &operator=(const DatabaseManager &) = delete;

    bool createTables();          // 建表
    bool initDefaultData();       // 初始化管理员账号

    // 确保指定账号存在（不存在则插入），供初始化默认账号使用
    bool ensureUser(const QString &username, const QString &password);

    QString m_connectionName;     // 连接名
    QString m_databasePath;       // 数据库文件路径
    QString m_errorString;        // 错误信息
    bool m_opened;                // 是否已打开
};

#endif // DATABASEMANAGER_H
