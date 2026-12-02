#ifndef DOCTORMODEL_H
#define DOCTORMODEL_H

/*
 * ============================ Model 层 ============================
 * DoctorModel —— 医生表（doctor）数据访问（选做模块）
 * ==================================================================
 */

#include <QList>
#include <QString>

struct DoctorData
{
    int     id           = -1;   // 主键
    QString name;                // 姓名
    int     departmentId = -1;   // 所属科室 id
    QString title;               // 职称
    QString phone;               // 手机号
};

class DoctorModel
{
public:
    DoctorModel();

    QList<DoctorData> queryAll(QString *errorMsg = nullptr);
    QList<DoctorData> searchByName(const QString &keyword, QString *errorMsg = nullptr);
    bool queryById(int id, DoctorData *out, QString *errorMsg = nullptr);

    int  insertDoctor(const DoctorData &data, QString *errorMsg = nullptr);
    bool updateDoctor(const DoctorData &data, QString *errorMsg = nullptr);
    bool deleteDoctor(int id, QString *errorMsg = nullptr);

    // 数据校验：姓名非空、手机号 11 位数字
    bool validate(const DoctorData &data, QString *errorMsg, QString *invalidField);

    QString lastError() const { return m_lastError; }

private:
    QString m_lastError;
};

#endif // DOCTORMODEL_H
