#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QComboBox>
#include <QDialog>
#include <QLineEdit>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QDateTimeEdit>
#include <QTextEdit>
#include <QLabel>
#include "models.h"

class SessionDialog : public QDialog {
    Q_OBJECT
public:
    explicit SessionDialog(QWidget* parent = nullptr, int edit_id = -1, int default_technique_id = -1);
    Session session() const;
    QList<SessionItem>      sessionItems() const;
    QList<SessionEquipment> sessionEquipment() const;

private slots:
    void addItemRow(int item_id = -1, double qty = 1.0, bool is_expense = false);
    void addEquipmentRow(int eq_id = -1, int uses = 1);

private:
    QComboBox*      m_technique;
    QSpinBox*       m_hours;
    QSpinBox*       m_minutes;
    QSpinBox*       m_seconds;
    QDateTimeEdit*  m_date;
    QTextEdit*      m_notes;
    QTableWidget*   m_items_table;
    QTableWidget*   m_equip_table;
    int             m_edit_id;
};

class SessionsWidget : public QWidget {
    Q_OBJECT
public:
    explicit SessionsWidget(QWidget* parent = nullptr);
private slots:
    void refresh();
    void addSession();
    void editSession();
    void deleteSession();
    void onTechniqueFilterChanged();
private:
    QTableWidget* m_table;
    QComboBox*    m_filter_technique;
    QPushButton*  m_btn_add;
    QPushButton*  m_btn_edit;
    QPushButton*  m_btn_del;
};
