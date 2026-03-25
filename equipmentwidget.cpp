#include "equipmentwidget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>
#include <QCompleter>

static void makeSearchable(QComboBox* combo) {
    combo->setEditable(true);
    combo->setInsertPolicy(QComboBox::NoInsert);
    auto* c = new QCompleter(combo->model(), combo);
    c->setFilterMode(Qt::MatchContains);
    c->setCaseSensitivity(Qt::CaseInsensitive);
    combo->setCompleter(c);
}

// ---- EquipmentDialog ----

EquipmentDialog::EquipmentDialog(QWidget* parent, int edit_id)
    : QDialog(parent), m_edit_id(edit_id)
{
    setWindowTitle(edit_id < 0 ? "Novo Equipamento" : "Editar Equipamento");
    auto* form = new QFormLayout;

    m_name = new QLineEdit;
    form->addRow("Nome:", m_name);

    m_item = new QComboBox;
    m_item->addItem("(nenhum item vinculado)", -1);
    for (const auto& it : Database::instance().getItems())
        m_item->addItem(it.name, it.id);
    makeSearchable(m_item);
    form->addRow("Item associado:", m_item);

    m_total_uses = new QSpinBox;
    m_total_uses->setMinimum(1);
    m_total_uses->setMaximum(999999);
    m_total_uses->setValue(25);
    form->addRow("Usos totais antes de quebrar:", m_total_uses);

    auto* hint = new QLabel("<i>Bigorna normal: 25 usos por estágio (3 estágios = 75 total)</i>");
    form->addRow("", hint);

    m_notes = new QTextEdit;
    m_notes->setMaximumHeight(60);
    form->addRow("Notas:", m_notes);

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
        for (const auto& eq : Database::instance().getEquipmentTypes()) {
            if (eq.id == edit_id) {
                m_name->setText(eq.name);
                int idx = m_item->findData(eq.item_id);
                if (idx >= 0) m_item->setCurrentIndex(idx);
                m_total_uses->setValue(eq.total_uses);
                m_notes->setPlainText(eq.notes);
                break;
            }
        }
    }
}

EquipmentType EquipmentDialog::equipmentType() const {
    EquipmentType eq;
    eq.id         = m_edit_id;
    eq.name       = m_name->text().trimmed();
    eq.item_id    = m_item->currentData().toInt();
    eq.total_uses = m_total_uses->value();
    eq.notes      = m_notes->toPlainText().trimmed();
    return eq;
}

// ---- EquipmentWidget ----

EquipmentWidget::EquipmentWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    auto* btn_layout = new QHBoxLayout;
    m_btn_add  = new QPushButton("Novo Equipamento");
    m_btn_edit = new QPushButton("Editar");
    m_btn_del  = new QPushButton("Excluir");
    btn_layout->addWidget(m_btn_add);
    btn_layout->addWidget(m_btn_edit);
    btn_layout->addWidget(m_btn_del);
    btn_layout->addStretch();

    auto* info = new QLabel(
        "Equipamentos com depreciação: cadastre aqui itens como bigornas, ferramentas, etc. "
        "A depreciação é calculada como: (preço do item / usos totais) × usos por sessão.");
    info->setWordWrap(true);
    layout->addWidget(info);
    layout->addLayout(btn_layout);

    m_table = new QTableWidget;
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"ID", "Nome", "Item Vinculado", "Usos Totais", "Notas"});
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    layout->addWidget(m_table);

    connect(m_btn_add,  &QPushButton::clicked, this, &EquipmentWidget::addEquipment);
    connect(m_btn_edit, &QPushButton::clicked, this, &EquipmentWidget::editEquipment);
    connect(m_btn_del,  &QPushButton::clicked, this, &EquipmentWidget::deleteEquipment);
    connect(m_table, &QTableWidget::doubleClicked, this, &EquipmentWidget::editEquipment);

    refresh();
}

void EquipmentWidget::refresh() {
    m_table->setRowCount(0);
    auto items = Database::instance().getItems();
    QMap<int,QString> item_names;
    for (const auto& it : items) item_names[it.id] = it.name;

    for (const auto& eq : Database::instance().getEquipmentTypes()) {
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(eq.id)));
        m_table->setItem(row, 1, new QTableWidgetItem(eq.name));
        m_table->setItem(row, 2, new QTableWidgetItem(eq.item_id >= 0 ? item_names.value(eq.item_id, "?") : "(sem item)"));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(eq.total_uses)));
        m_table->setItem(row, 4, new QTableWidgetItem(eq.notes));
    }
}

void EquipmentWidget::addEquipment() {
    EquipmentDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    auto eq = dlg.equipmentType();
    if (eq.name.isEmpty()) { QMessageBox::warning(this, "Erro", "Nome obrigatório."); return; }
    if (Database::instance().addEquipmentType(eq) < 0) {
        QMessageBox::critical(this, "Erro", Database::instance().lastError());
        return;
    }
    refresh();
}

void EquipmentWidget::editEquipment() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    EquipmentDialog dlg(this, id);
    if (dlg.exec() != QDialog::Accepted) return;
    if (!Database::instance().updateEquipmentType(dlg.equipmentType())) {
        QMessageBox::critical(this, "Erro", Database::instance().lastError());
        return;
    }
    refresh();
}

void EquipmentWidget::deleteEquipment() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    if (QMessageBox::question(this, "Confirmar", "Excluir equipamento?") != QMessageBox::Yes) return;
    if (!Database::instance().deleteEquipmentType(id)) {
        QMessageBox::critical(this, "Erro", Database::instance().lastError());
        return;
    }
    refresh();
}
