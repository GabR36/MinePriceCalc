#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QLabel>

class SellListWidget : public QWidget {
    Q_OBJECT
public:
    explicit SellListWidget(QWidget* parent = nullptr);
    void refresh();

private:
    QTableWidget* m_table;
    QLabel*       m_lbl_count;
};
