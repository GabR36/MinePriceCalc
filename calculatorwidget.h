#pragma once
#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QTableWidget>
#include <QGroupBox>
#include "models.h"

class CalculatorWidget : public QWidget {
    Q_OBJECT
public:
    explicit CalculatorWidget(QWidget* parent = nullptr);
    void refreshTechniques();

signals:
    void pricesSaved();

private slots:
    void calculate();
    void saveOwnPrices();

private:
    void showAverageSession(const AverageSession& avg);
    void showPriceResult(const PriceCalculationResult& result, const AverageSession& avg);

    QComboBox*    m_technique;
    QPushButton*  m_btn_calc;
    QPushButton*  m_btn_save_own;

    // Sessão média
    QLabel*       m_lbl_sessions;
    QLabel*       m_lbl_avg_time;
    QTableWidget* m_avg_items_table;
    QTableWidget* m_avg_equip_table;

    // Resultado
    QLabel*       m_lbl_total_value;
    QLabel*       m_lbl_expense_cost;
    QLabel*       m_lbl_depreciation;
    QLabel*       m_lbl_remaining;
    QLabel*       m_lbl_can_produce;
    QLabel*       m_lbl_profit_rate;
    QTableWidget* m_expense_result_table;
    QTableWidget* m_income_result_table;

    AverageSession         m_last_avg;
    PriceCalculationResult m_last_result;
};
