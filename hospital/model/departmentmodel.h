#ifndef DEPARTMENTMODEL_H
#define DEPARTMENTMODEL_H

/*
 * ============================ Model 层 ============================
 * DepartmentModel —— 科室表（department）数据访问（选做模块）
 * ==================================================================
 */

#include <QList>
#include <QString>

struct DepartmentData
{
    int     id       = -1;   // 主键
    QString deptName;        // 科室名称（唯一）
    QString deptDesc;        // 科室描述
};

class DepartmentModel
{
public:
    DepartmentModel();

    QList<DepartmentData> queryAll(QString *errorMsg = nullptr);
    QList<DepartmentData> searchByName(const QString &keyword, QString *errorMsg = nullptr);
    bool queryById(int id, DepartmentData *out, QString *errorMsg = nullptr);

    int  insertDepartment(const DepartmentData &data, QString *errorMsg = nullptr);
    bool updateDepartment(const DepartmentData &data, QString *errorMsg = nullptr);
    bool deleteDepartment(int id, QString *errorMsg = nullptr);

    // 科室名是否已存在（excludeId 用于修改时排除自身）
    bool deptNameExists(const QString &deptName, int excludeId = -1);

    // 数据校验：科室名非空
    bool validate(const DepartmentData &data, QString *errorMsg, QString *invalidField);

    QString lastError() const { return m_lastError; }

private:
    QString m_lastError;
};

#endif // DEPARTMENTMODEL_H
