#ifndef PATIENTVIEWMODEL_H
#define PATIENTVIEWMODEL_H

/*
 * ========================== ViewModel 层 ==========================
 * PatientViewModel —— 患者管理视图模型
 * ------------------------------------------------------------------
 * 持有 PatientModel（数据访问）与 PatientTableModel（表格数据模型），
 * 对外提供：加载 / 查找 / 新增 / 修改 / 删除 / 刷新 接口。
 * View 层只调用本类接口，不写任何 SQL。
 * ==================================================================
 */

#include <QObject>
#include <QString>

#include "model/patientmodel.h"

class PatientTableModel;

class PatientViewModel : public QObject
{
    Q_OBJECT

public:
    explicit PatientViewModel(QObject *parent = nullptr);
    ~PatientViewModel() override;

    // 表格数据模型（交给 QTableView::setModel）
    PatientTableModel *tableModel() const;

    // 加载全部患者
    bool loadAll();

    // 按姓名模糊查找；keyword 为空则加载全部
    bool search(const QString &keyword);

    // 新增患者（内部做校验 + 唯一性检查 + 写日志）
    bool addPatient(const PatientData &data, QString *errorMsg, QString *invalidField);

    // 修改患者
    bool updatePatient(const PatientData &data, QString *errorMsg, QString *invalidField);

    // 删除患者
    bool deletePatient(int id, QString *errorMsg);

    // 按主键取患者数据（修改弹窗回填用）
    bool patientById(int id, PatientData *out, QString *errorMsg);

    // 最近一次错误信息
    QString lastError() const;

private:
    PatientModel      *m_model;       // Model 层：数据访问
    PatientTableModel *m_tableModel;  // ViewModel 层：表格数据模型
    QString            m_lastError;
};

#endif // PATIENTVIEWMODEL_H
