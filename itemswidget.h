#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QDialog>
#include <QLineEdit>
#include <QCheckBox>
#include <QComboBox>
#include <QTextEdit>
#include <QTableWidget>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QLabel>
#include "models.h"

class ItemDialog : public QDialog {
    Q_OBJECT
public:
    explicit ItemDialog(QWidget* parent = nullptr, int edit_id = -1);
    Item item() const;
private slots:
    void onEnchantedToggled(bool checked);
    void onEquipmentToggled(bool checked);
    void onCompositeToggled(bool checked);
    void addRecipeRow(int component_id = -1, double qty = 1.0);
    void removeRecipeRow();
    void accept() override;
private:
    QLineEdit*    m_name;
    QCheckBox*    m_enchanted;
    QLineEdit*    m_enchantments;
    QComboBox*    m_base_item;
    QCheckBox*    m_composite;
    QComboBox*    m_price_source;
    QTextEdit*    m_notes;
    QTableWidget* m_recipe_table;
    QPushButton*  m_add_recipe;
    QPushButton*  m_remove_recipe;
    int           m_edit_id;
    Item          m_item;
    QDoubleSpinBox* m_price;
    QSpinBox*       m_total_uses;
    QCheckBox*      m_equipment;
};

class ItemsWidget : public QWidget {
    Q_OBJECT
public:
    explicit ItemsWidget(QWidget* parent = nullptr);
private slots:
    void refresh();
    void addItem();
    void editItem();
    void deleteItem();
    void filterItems();
private:
    QTableWidget* m_table;
    QPushButton*  m_btn_add;
    QPushButton*  m_btn_edit;
    QPushButton*  m_btn_del;
    QLineEdit*    m_search;
};
