#include "viewmodel/operlogviewmodel.h"
#include "viewmodel/operlogtablemodel.h"

OperLogViewModel::OperLogViewModel(QObject *parent)
    : QObject(parent)
    , m_model(new OperLogModel())
    , m_tableModel(new OperLogTableModel(this))
{
}

OperLogViewModel::~OperLogViewModel()
{
    delete m_model;
    m_model = nullptr;
}

OperLogTableModel *OperLogViewModel::tableModel() const
{
    return m_tableModel;
}

bool OperLogViewModel::loadAll()
{
    QString err;
    const QList<OperLogData> list = m_model->queryAll(&err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setLogs(list);
    return true;
}

bool OperLogViewModel::search(const QString &keyword)
{
    const QString kw = keyword.trimmed();
    if (kw.isEmpty()) {
        return loadAll();
    }

    QString err;
    const QList<OperLogData> list = m_model->search(kw, &err);
    if (!err.isEmpty()) {
        m_lastError = err;
        return false;
    }
    m_tableModel->setLogs(list);
    return true;
}

bool OperLogViewModel::clearAll()
{
    QString err;
    if (!m_model->clearAll(&err)) {
        m_lastError = err;
        return false;
    }
    return loadAll();
}

QString OperLogViewModel::lastError() const
{
    return m_lastError;
}
