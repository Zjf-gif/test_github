#include "viewmodel/departmentviewmodel.h"
#include "viewmodel/departmenttablemodel.h"
#include "viewmodel/logviewmodel.h"

DepartmentViewModel::DepartmentViewModel(QObject *parent)
    : QObject(parent)
    , m_model(new DepartmentModel())
    , m_tableModel(new DepartmentTableModel(this))
{
}

DepartmentViewModel::~DepartmentViewModel()
{
    delete m_model;
    m_model = nullptr;
}

DepartmentTableModel *DepartmentViewModel::tableModel() const
{
    return m_tableModel;
}

bool DepartmentViewModel::loadAll()
{
    QString err;
    const QList<DepartmentData> list = m_model->queryAll(&err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setDepartments(list);
    return true;
}

bool DepartmentViewModel::search(const QString &keyword)
{
    const QString kw = keyword.trimmed();
    if (kw.isEmpty()) {
        return loadAll();
    }

    QString err;
    const QList<DepartmentData> list = m_model->searchByName(kw, &err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setDepartments(list);
    LogViewModel::instance().log(QStringLiteral("查询"),
                                 QStringLiteral("查询科室，关键词：%1，结果 %2 条")
                                     .arg(kw).arg(list.size()));
    return true;
}

bool DepartmentViewModel::addDepartment(const DepartmentData &data, QString *errorMsg, QString *invalidField)
{
    QString msg;
    QString field;
    if (!m_model->validate(data, &msg, &field)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = field;
        return false;
    }

    const int newId = m_model->insertDepartment(data, &msg);
    if (newId < 0) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = QStringLiteral("deptName");
        return false;
    }

    DepartmentData saved = data;
    saved.id = newId;
    m_tableModel->appendDepartment(saved);

    LogViewModel::instance().log(QStringLiteral("新增"),
                                 QStringLiteral("新增科室：%1").arg(saved.deptName));
    return true;
}

bool DepartmentViewModel::updateDepartment(const DepartmentData &data, QString *errorMsg, QString *invalidField)
{
    QString msg;
    QString field;
    if (!m_model->validate(data, &msg, &field)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = field;
        return false;
    }

    if (!m_model->updateDepartment(data, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        if (invalidField) *invalidField = QStringLiteral("deptName");
        return false;
    }

    for (int row = 0; row < m_tableModel->rowCount(); ++row) {
        if (m_tableModel->idAt(row) == data.id) {
            m_tableModel->updateDepartmentAt(row, data);
            break;
        }
    }

    LogViewModel::instance().log(QStringLiteral("修改"),
                                 QStringLiteral("修改科室：%1（ID：%2）")
                                     .arg(data.deptName).arg(data.id));
    return true;
}

bool DepartmentViewModel::deleteDepartment(int id, QString *errorMsg)
{
    QString msg;
    if (!m_model->deleteDepartment(id, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }

    for (int row = 0; row < m_tableModel->rowCount(); ++row) {
        if (m_tableModel->idAt(row) == id) {
            m_tableModel->removeDepartmentAt(row);
            break;
        }
    }

    LogViewModel::instance().log(QStringLiteral("删除"),
                                 QStringLiteral("删除科室，ID：%1").arg(id));
    return true;
}

bool DepartmentViewModel::departmentById(int id, DepartmentData *out, QString *errorMsg)
{
    QString msg;
    if (!m_model->queryById(id, out, &msg)) {
        m_lastError = msg;
        if (errorMsg) *errorMsg = msg;
        return false;
    }
    return true;
}

QString DepartmentViewModel::lastError() const
{
    return m_lastError;
}
