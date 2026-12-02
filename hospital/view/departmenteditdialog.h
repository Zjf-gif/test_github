#ifndef DEPARTMENTEDITDIALOG_H
#define DEPARTMENTEDITDIALOG_H

/*
 * ============================= View 层 =============================
 * DepartmentEditDialog —— 编辑科室信息对话框（模态，选做模块）
 * ==================================================================
 */

#include <QDialog>

namespace Ui {
class DepartmentEditDialog;
}

class DepartmentViewModel;

class DepartmentEditDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode {
        AddMode = 0,
        EditMode
    };

    explicit DepartmentEditDialog(Mode mode, QWidget *parent = nullptr);
    ~DepartmentEditDialog() override;

    void setDepartmentId(int id);

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupUiStyle();
    void clearForm();
    void fillForm(int id);
    void markInvalid(const QString &field);
    void clearInvalidMarks();
    void showWarning(const QString &title, const QString &text);

    Ui::DepartmentEditDialog *ui;
    DepartmentViewModel      *m_viewModel;
    Mode                      m_mode;
    int                       m_departmentId;
};

#endif // DEPARTMENTEDITDIALOG_H
