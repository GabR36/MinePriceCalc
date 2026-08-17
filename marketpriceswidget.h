#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QDialog>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QLineEdit>
#include <QLabel>

class MarketPriceDialog : public QDialog {
    Q_OBJECT
public:
    explicit MarketPriceDialog(QWidget* parent = nullptr, int item_id = -1);
    int    selectedItemId() const;
    double price() const;
    QString notes() const;
private:
    QComboBox*      m_item;
    QDoubleSpinBox* m_price;
    QLineEdit*      m_notes;
};

class MarketPricesWidget : public QWidget {
    Q_OBJECT
public:
    explicit MarketPricesWidget(QWidget* parent = nullptr);
    void refresh();
private slots:
    void addPrice();
    void editPrice();
    void deletePrice();
private:
    QTableWidget* m_table;
    QPushButton*  m_btn_add;
    QPushButton*  m_btn_edit;
    QPushButton*  m_btn_del;
};
