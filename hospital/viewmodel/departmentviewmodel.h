#ifndef DEPARTMENTVIEWMODEL_H
#define DEPARTMENTVIEWMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * DepartmentViewModel —— 科室管理视图模型（选做模块）
 * ==================================================================
 */

#include <QObject>
#include <QString>

#include "model/departmentmodel.h"

class DepartmentTableModel;

class DepartmentViewModel : public QObject
{
    Q_OBJECT

public:
    explicit DepartmentViewModel(QObject *parent = nullptr);
    ~DepartmentViewModel() override;

    DepartmentTableModel *tableModel() const;

    bool loadAll();
    bool search(const QString &keyword);

    bool addDepartment(const DepartmentData &data, QString *errorMsg, QString *invalidField);
    bool updateDepartment(const DepartmentData &data, QString *errorMsg, QString *invalidField);
    bool deleteDepartment(int id, QString *errorMsg);
    bool departmentById(int id, DepartmentData *out, QString *errorMsg);

    QString lastError() const;

private:
    DepartmentModel      *m_model;
    DepartmentTableModel *m_tableModel;
    QString               m_lastError;
};

#endif // DEPARTMENTVIEWMODEL_H
