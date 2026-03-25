#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QTextEdit>
#include "models.h"

class EquipmentDialog : public QDialog {
    Q_OBJECT
public:
    explicit EquipmentDialog(QWidget* parent = nullptr, int edit_id = -1);
    EquipmentType equipmentType() const;
private:
    QLineEdit* m_name;
    QComboBox* m_item;
    QSpinBox*  m_total_uses;
    QTextEdit* m_notes;
    int        m_edit_id;
};

class EquipmentWidget : public QWidget {
    Q_OBJECT
public:
    explicit EquipmentWidget(QWidget* parent = nullptr);
private slots:
    void refresh();
    void addEquipment();
    void editEquipment();
    void deleteEquipment();
private:
    QTableWidget* m_table;
    QPushButton*  m_btn_add;
    QPushButton*  m_btn_edit;
    QPushButton*  m_btn_del;
};
