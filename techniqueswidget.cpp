#include "techniqueswidget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>

// ---- TechniqueDialog ----

TechniqueDialog::TechniqueDialog(QWidget* parent, int edit_id)
    : QDialog(parent), m_edit_id(edit_id)
{
    setWindowTitle(edit_id < 0 ? "Nova Técnica" : "Editar Técnica");
    setMinimumWidth(420);
    auto* form = new QFormLayout;

    m_name = new QLineEdit;
    form->addRow("Nome:", m_name);

    m_description = new QTextEdit;
    m_description->setMaximumHeight(80);
    form->addRow("Descrição:", m_description);

    m_melt = new QDoubleSpinBox;
    m_melt->setMinimum(0.0);
    m_melt->setMaximum(9999999.0);
    m_melt->setDecimals(4);
    m_melt->setSingleStep(1.0);
    form->addRow("Melt (valor/hora de trabalho):", m_melt);

    auto* hint = new QLabel(
        "<i>Melt = valor gerado por hora de trabalho da técnica.<br>"
        "Ex: se você ganha 120 diamantes/hora → melt = 120.<br>"
        "A unidade depende da sua moeda do servidor.</i>");
    hint->setWordWrap(true);
    form->addRow("", hint);

    auto* btns = new QHBoxLayout;
    auto* ok  = new QPushButton("OK");
    auto* can = new QPushButton("Cancelar");
    btns->addStretch();
    btns->addWidget(ok);
    btns->addWidget(can);

    auto* layout = new QVBoxLayout(this);
    layout->addLayout(form);
    layout->addLayout(btns);

    connect(ok,  &QPushButton::clicked, this, &QDialog::accept);
    connect(can, &QPushButton::clicked, this, &QDialog::reject);

    if (edit_id >= 0) {
        Technique t = Database::instance().getTechnique(edit_id);
        m_name->setText(t.name);
        m_description->setPlainText(t.description);
        m_melt->setValue(t.melt);
    }
}

Technique TechniqueDialog::technique() const {
    Technique t;
    t.id          = m_edit_id;
    t.name        = m_name->text().trimmed();
    t.description = m_description->toPlainText().trimmed();
    t.melt        = m_melt->value();
    return t;
}

// ---- TechniquesWidget ----

TechniquesWidget::TechniquesWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    auto* btn_layout = new QHBoxLayout;
    m_btn_add  = new QPushButton("Nova Técnica");
    m_btn_edit = new QPushButton("Editar");
    m_btn_del  = new QPushButton("Excluir");
    btn_layout->addWidget(m_btn_add);
    btn_layout->addWidget(m_btn_edit);
    btn_layout->addWidget(m_btn_del);
    btn_layout->addStretch();
    layout->addLayout(btn_layout);

    m_table = new QTableWidget;
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"ID", "Nome", "Melt (valor/hora)", "Descrição"});
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    layout->addWidget(m_table);

    connect(m_btn_add,  &QPushButton::clicked, this, &TechniquesWidget::addTechnique);
    connect(m_btn_edit, &QPushButton::clicked, this, &TechniquesWidget::editTechnique);
    connect(m_btn_del,  &QPushButton::clicked, this, &TechniquesWidget::deleteTechnique);
    connect(m_table, &QTableWidget::doubleClicked, this, &TechniquesWidget::editTechnique);

    refresh();
}

void TechniquesWidget::refresh() {
    m_table->setRowCount(0);
    for (const auto& t : Database::instance().getTechniques()) {
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(t.id)));
        m_table->setItem(row, 1, new QTableWidgetItem(t.name));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(t.melt, 'f', 2)));
        m_table->setItem(row, 3, new QTableWidgetItem(t.description));
    }
}

void TechniquesWidget::addTechnique() {
    TechniqueDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    Technique t = dlg.technique();
    if (t.name.isEmpty()) { QMessageBox::warning(this, "Erro", "Nome obrigatório."); return; }
    if (Database::instance().addTechnique(t) < 0) {
        QMessageBox::critical(this, "Erro", Database::instance().lastError());
        return;
    }
    refresh();
}

void TechniquesWidget::editTechnique() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    TechniqueDialog dlg(this, id);
    if (dlg.exec() != QDialog::Accepted) return;
    if (!Database::instance().updateTechnique(dlg.technique())) {
        QMessageBox::critical(this, "Erro", Database::instance().lastError());
        return;
    }
    refresh();
}

void TechniquesWidget::deleteTechnique() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    QString name = m_table->item(row, 1)->text();
    if (QMessageBox::question(this, "Confirmar",
        QString("Excluir '%1' e todas as suas sessões?").arg(name))
        != QMessageBox::Yes) return;
    if (!Database::instance().deleteTechnique(id)) {
        QMessageBox::critical(this, "Erro", Database::instance().lastError());
        return;
    }
    refresh();
}
