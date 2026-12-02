#ifndef PATIENTMODEL_H
#define PATIENTMODEL_H

/*
 * ============================ Model 层 ============================
 * PatientModel —— 患者表（patient）数据访问
 * ------------------------------------------------------------------
 * 只负责 SQL 执行、数据校验，不包含任何界面控件。
 * 日期统一以文本 "yyyy/MM/dd" 存储，避免日期解析错乱。
 * ==================================================================
 */

#include <QList>
#include <QString>

// 患者数据结构（纯数据，不含界面元素）
struct PatientData
{
    int     id       = -1;      // 主键，-1 表示新增
    QString name;               // 姓名
    QString idCard;             // 身份证号（唯一）
    QString gender;             // 性别：男 / 女
    QString birthday;           // 出生日期 yyyy/MM/dd
    double  height   = 0.0;     // 身高 cm
    double  weight   = 0.0;     // 体重 kg
    QString phone;              // 手机号
};

class PatientModel
{
public:
    PatientModel();

    // 查询全部患者
    QList<PatientData> queryAll(QString *errorMsg = nullptr);

    // 按姓名模糊查询
    QList<PatientData> searchByName(const QString &keyword, QString *errorMsg = nullptr);

    // 按主键查询单条
    bool queryById(int id, PatientData *out, QString *errorMsg = nullptr);

    // 新增患者（id 自动生成），成功返回新 id，失败返回 -1
    int insertPatient(const PatientData &data, QString *errorMsg = nullptr);

    // 修改患者（按 id 更新）
    bool updatePatient(const PatientData &data, QString *errorMsg = nullptr);

    // 删除患者
    bool deletePatient(int id, QString *errorMsg = nullptr);

    // 身份证号是否已存在（excludeId 用于修改时排除自身）
    bool idCardExists(const QString &idCard, int excludeId = -1);

    // 数据校验：姓名非空、身份证 18 位、手机号 11 位数字
    // 校验失败返回 false，errorMsg 给出原因，invalidField 给出出错字段名
    bool validate(const PatientData &data, QString *errorMsg, QString *invalidField);

    QString lastError() const { return m_lastError; }

private:
    QString m_lastError;
};

#endif // PATIENTMODEL_H
