#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include "models.h"

class TechniqueDialog : public QDialog {
    Q_OBJECT
public:
    explicit TechniqueDialog(QWidget* parent = nullptr, int edit_id = -1);
    Technique technique() const;
private:
    QLineEdit*      m_name;
    QTextEdit*      m_description;
    int             m_edit_id;
};

class TechniquesWidget : public QWidget {
    Q_OBJECT
public:
    explicit TechniquesWidget(QWidget* parent = nullptr);
private slots:
    void refresh();
    void addTechnique();
    void editTechnique();
    void deleteTechnique();
    void saveMelt();
private:
    QDoubleSpinBox* m_melt;
    QTableWidget*   m_table;
    QPushButton*    m_btn_add;
    QPushButton*    m_btn_edit;
    QPushButton*    m_btn_del;
};
