#include "techniqueswidget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>
#include <QGroupBox>

// ---- TechniqueDialog ----

TechniqueDialog::TechniqueDialog(QWidget* parent, int edit_id)
    : QDialog(parent), m_edit_id(edit_id)
{
    setWindowTitle(edit_id < 0 ? "New Technique" : "Edit Technique");
    setMinimumWidth(380);
    auto* form = new QFormLayout;

    m_name = new QLineEdit;
    form->addRow("Name:", m_name);

    m_description = new QTextEdit;
    m_description->setMaximumHeight(80);
    form->addRow("Description:", m_description);

    auto* btns = new QHBoxLayout;
    auto* ok  = new QPushButton("OK");
    auto* can = new QPushButton("Cancel");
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
    }
}

Technique TechniqueDialog::technique() const {
    Technique t;
    t.id          = m_edit_id;
    t.name        = m_name->text().trimmed();
    t.description = m_description->toPlainText().trimmed();
    return t;
}

// ---- TechniquesWidget ----

TechniquesWidget::TechniquesWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    // Global melt configuration
    auto* melt_group = new QGroupBox("Global Settings");
    auto* melt_layout = new QHBoxLayout(melt_group);
    melt_layout->addWidget(new QLabel("Melt (value/hour of work):"));
    m_melt = new QDoubleSpinBox;
    m_melt->setMinimum(0.0);
    m_melt->setMaximum(9999999.0);
    m_melt->setDecimals(4);
    m_melt->setSingleStep(1.0);
    m_melt->setValue(Database::instance().getMelt());
    melt_layout->addWidget(m_melt);
    auto* btn_save_melt = new QPushButton("Save");
    melt_layout->addWidget(btn_save_melt);
    melt_layout->addStretch();
    auto* hint = new QLabel("<i>Value generated per hour of work. Used by all techniques.</i>");
    melt_layout->addWidget(hint);
    layout->addWidget(melt_group);

    // Technique buttons
    auto* btn_layout = new QHBoxLayout;
    m_btn_add  = new QPushButton("New Technique");
    m_btn_edit = new QPushButton("Edit");
    m_btn_del  = new QPushButton("Delete");
    btn_layout->addWidget(m_btn_add);
    btn_layout->addWidget(m_btn_edit);
    btn_layout->addWidget(m_btn_del);
    btn_layout->addStretch();
    layout->addLayout(btn_layout);

    m_table = new QTableWidget;
    m_table->setColumnCount(3);
    m_table->setHorizontalHeaderLabels({"ID", "Name", "Description"});
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    layout->addWidget(m_table);

    connect(btn_save_melt, &QPushButton::clicked, this, &TechniquesWidget::saveMelt);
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
        m_table->setItem(row, 2, new QTableWidgetItem(t.description));
    }
}

void TechniquesWidget::saveMelt() {
    if (!Database::instance().setMelt(m_melt->value())) {
        QMessageBox::critical(this, "Error", Database::instance().lastError());
        return;
    }
    QMessageBox::information(this, "Saved",
        QString("Melt saved: %1 per hour.").arg(m_melt->value()));
}

void TechniquesWidget::addTechnique() {
    TechniqueDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    Technique t = dlg.technique();
    if (t.name.isEmpty()) { QMessageBox::warning(this, "Error", "Name is required."); return; }
    if (Database::instance().addTechnique(t) < 0) {
        QMessageBox::critical(this, "Error", Database::instance().lastError());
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
        QMessageBox::critical(this, "Error", Database::instance().lastError());
        return;
    }
    refresh();
}

void TechniquesWidget::deleteTechnique() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    QString name = m_table->item(row, 1)->text();
    if (QMessageBox::question(this, "Confirm",
        QString("Delete '%1' and all its sessions?").arg(name))
        != QMessageBox::Yes) return;
    if (!Database::instance().deleteTechnique(id)) {
        QMessageBox::critical(this, "Error", Database::instance().lastError());
        return;
    }
    refresh();
}
