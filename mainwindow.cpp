#include "mainwindow.h"
#include "itemswidget.h"
#include "marketpriceswidget.h"
#include "equipmentwidget.h"
#include "techniqueswidget.h"
#include "sessionswidget.h"
#include "calculatorwidget.h"
#include <QStatusBar>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("MinePriceCalc");
    resize(1100, 700);

    m_tabs = new QTabWidget(this);
    setCentralWidget(m_tabs);

    m_tabs->addTab(new ItemsWidget(m_tabs),        "Itens");
    m_tabs->addTab(new MarketPricesWidget(m_tabs), "Preços de Mercado");
    m_tabs->addTab(new EquipmentWidget(m_tabs),    "Equipamentos");
    m_tabs->addTab(new TechniquesWidget(m_tabs),   "Técnicas");
    m_tabs->addTab(new SessionsWidget(m_tabs),     "Sessões");

    auto* calc = new CalculatorWidget(m_tabs);
    m_tabs->addTab(calc, "Calculadora");

    connect(m_tabs, &QTabWidget::currentChanged, this, [this, calc](int index) {
        if (m_tabs->widget(index) == calc)
            calc->refreshTechniques();
    });

    statusBar()->showMessage("Pronto");
}
