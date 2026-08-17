#include "itemswidget.h"
#include "database.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QHeaderView>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QCompleter>

static void makeSearchable(QComboBox* combo) {
    combo->setEditable(true);
    combo->setInsertPolicy(QComboBox::NoInsert);
    auto* c = new QCompleter(combo->model(), combo);
    c->setFilterMode(Qt::MatchContains);
    c->setCaseSensitivity(Qt::CaseInsensitive);
    combo->setCompleter(c);
}

// ---- ItemDialog ----

ItemDialog::ItemDialog(QWidget* parent, int edit_id)
    : QDialog(parent), m_edit_id(edit_id)
{
    setWindowTitle(edit_id < 0 ? "New Item" : "Edit Item");
    setMinimumWidth(500);

    auto* form = new QFormLayout;

    m_name = new QLineEdit;
    form->addRow("Name:", m_name);

    m_enchanted = new QCheckBox("Is enchanted");
    form->addRow("", m_enchanted);

    m_enchantments = new QLineEdit;
    m_enchantments->setPlaceholderText("e.g.: Sharpness:5,Unbreaking:3");
    m_enchantments->setEnabled(false);
    form->addRow("Enchantments:", m_enchantments);

    m_base_item = new QComboBox;
    m_base_item->addItem("(none)", -1);
    for (const auto& it : Database::instance().getItems()) {
        if (it.id != edit_id)
            m_base_item->addItem(it.name, it.id);
    }
    makeSearchable(m_base_item);
    m_base_item->setEnabled(false);
    form->addRow("Base item:", m_base_item);

    m_composite = new QCheckBox("Is composite (made from other items)");
    form->addRow("", m_composite);

    m_price_source = new QComboBox;
    m_price_source->addItem("Lowest market price", "market");
    m_price_source->addItem("Own price (my production)", "own");
    m_price_source->addItem("Calculated from recipe", "recipe");
    form->addRow("Preferred price source:", m_price_source);

    m_notes = new QTextEdit;
    m_notes->setMaximumHeight(60);
    form->addRow("Notes:", m_notes);

    // Recipe (for composite items)
    auto* recipe_group = new QGroupBox("Recipe (ingredients)");
    auto* recipe_layout = new QVBoxLayout(recipe_group);
    m_recipe_table = new QTableWidget(0, 3);
    m_recipe_table->setHorizontalHeaderLabels({"Component", "Quantity", ""});
    m_recipe_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_recipe_table->setEnabled(false);
    auto* recipe_btns = new QHBoxLayout;
    m_add_recipe    = new QPushButton("+ Ingredient");
    m_remove_recipe = new QPushButton("- Remove");
    m_add_recipe->setEnabled(false);
    m_remove_recipe->setEnabled(false);
    recipe_btns->addWidget(m_add_recipe);
    recipe_btns->addWidget(m_remove_recipe);
    recipe_btns->addStretch();
    recipe_layout->addWidget(m_recipe_table);
    recipe_layout->addLayout(recipe_btns);

    m_equipment = new QCheckBox("Is equipment");
    form->addRow("", m_equipment);

    m_total_uses = new QSpinBox;
    m_total_uses->setMinimum(1);
    m_total_uses->setMaximum(999999);
    m_total_uses->setValue(25);
    m_total_uses->setEnabled(false);
    form->addRow("Total uses before breaking:", m_total_uses);

    auto* hint = new QLabel("<i>Regular anvil: 25 uses per stage (3 stages = 75 total)</i>");
    form->addRow("", hint);

    m_price = new QDoubleSpinBox;
    m_price->setMinimum(0.0);
    m_price->setMaximum(9999999.0);
    m_price->setDecimals(4);
    m_price->setSingleStep(0.1);
    form->addRow("Lowest price found:", m_price);

    auto* btns = new QHBoxLayout;
    auto* ok  = new QPushButton("OK");
    auto* can = new QPushButton("Cancel");
    btns->addStretch();
    btns->addWidget(ok);
    btns->addWidget(can);

    auto* main_layout = new QVBoxLayout(this);
    main_layout->addLayout(form);
    main_layout->addWidget(recipe_group);
    main_layout->addLayout(btns);

    connect(m_enchanted, &QCheckBox::toggled, this, &ItemDialog::onEnchantedToggled);
    connect(m_composite, &QCheckBox::toggled, this, &ItemDialog::onCompositeToggled);
    connect(m_add_recipe, &QPushButton::clicked, this, [this]{ addRecipeRow(); });
    connect(m_remove_recipe, &QPushButton::clicked, this, &ItemDialog::removeRecipeRow);
    connect(ok,  &QPushButton::clicked, this, &ItemDialog::accept);
    connect(can, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_equipment, &QCheckBox::toggled, this, &ItemDialog::onEquipmentToggled);

    // Load existing data
    if (edit_id >= 0) {
        Item it = Database::instance().getItem(edit_id);
        m_name->setText(it.name);
        m_notes->setPlainText(it.notes);
        m_enchanted->setChecked(it.is_enchanted);
        m_enchantments->setText(it.enchantments);
        m_price->setValue(it.price);
        m_equipment->setChecked(it.is_equipment);
        m_total_uses->setValue(it.total_uses);
        if (it.base_item_id >= 0) {
            int idx = m_base_item->findData(it.base_item_id);
            if (idx >= 0) m_base_item->setCurrentIndex(idx);
        }
        m_composite->setChecked(it.is_composite);
        int src_idx = m_price_source->findData(priceSourceToString(it.preferred_price_source));
        if (src_idx >= 0) m_price_source->setCurrentIndex(src_idx);

        if (it.is_composite) {
            auto recipes = Database::instance().getRecipes(edit_id);
            for (const auto& r : recipes) addRecipeRow(r.component_id, r.quantity);
        }
    }
}

void ItemDialog::onEnchantedToggled(bool checked) {
    m_enchantments->setEnabled(checked);
    m_base_item->setEnabled(checked);
}

void ItemDialog::onEquipmentToggled(bool checked)
{
    m_total_uses->setEnabled(checked);
}

void ItemDialog::onCompositeToggled(bool checked) {
    m_recipe_table->setEnabled(checked);
    m_add_recipe->setEnabled(checked);
    m_remove_recipe->setEnabled(checked);
}

void ItemDialog::addRecipeRow(int component_id, double qty) {
    int row = m_recipe_table->rowCount();
    m_recipe_table->insertRow(row);

    auto* combo = new QComboBox;
    for (const auto& it : Database::instance().getItems()) {
        if (it.id != m_edit_id)
            combo->addItem(it.name, it.id);
    }
    makeSearchable(combo);
    if (component_id >= 0) {
        int idx = combo->findData(component_id);
        if (idx >= 0) combo->setCurrentIndex(idx);
    }
    m_recipe_table->setCellWidget(row, 0, combo);

    auto* spin = new QDoubleSpinBox;
    spin->setMinimum(0.001);
    spin->setMaximum(99999);
    spin->setDecimals(3);
    spin->setValue(qty);
    m_recipe_table->setCellWidget(row, 1, spin);

    auto* del_btn = new QPushButton("X");
    del_btn->setMaximumWidth(30);
    connect(del_btn, &QPushButton::clicked, this, [this, row]{
        m_recipe_table->removeRow(m_recipe_table->currentRow() >= 0
                                  ? m_recipe_table->currentRow() : row);
    });
    m_recipe_table->setCellWidget(row, 2, del_btn);
}

void ItemDialog::removeRecipeRow() {
    int row = m_recipe_table->currentRow();
    if (row >= 0) m_recipe_table->removeRow(row);
}

void ItemDialog::accept() {
    if (m_name->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Error", "Item name is required.");
        return;
    }
    m_item.id              = m_edit_id;
    m_item.name            = m_name->text().trimmed();
    m_item.is_enchanted    = m_enchanted->isChecked();
    m_item.enchantments    = m_enchantments->text().trimmed();
    m_item.base_item_id    = m_base_item->currentData().toInt();
    m_item.is_composite    = m_composite->isChecked();
    m_item.preferred_price_source = priceSourceFromString(m_price_source->currentData().toString());
    m_item.notes           = m_notes->toPlainText().trimmed();
    m_item.price           = m_price->value();
    m_item.is_equipment    = m_equipment->isChecked();
    m_item.total_uses      = m_total_uses->value();

    QDialog::accept();
}

Item ItemDialog::item() const { return m_item; }

// ---- ItemsWidget ----

ItemsWidget::ItemsWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);

    auto* btn_layout = new QHBoxLayout;
    m_btn_add  = new QPushButton("New Item");
    m_btn_edit = new QPushButton("Edit");
    m_btn_del  = new QPushButton("Delete");
    btn_layout->addWidget(m_btn_add);
    btn_layout->addWidget(m_btn_edit);
    btn_layout->addWidget(m_btn_del);
    btn_layout->addStretch();
    layout->addLayout(btn_layout);

    auto* search_layout = new QHBoxLayout;

    auto* search_label = new QLabel("Filter:");
    m_search = new QLineEdit;
    m_search->setPlaceholderText("Search by ID or name...");
    m_search->setClearButtonEnabled(true);

    search_layout->addWidget(search_label);
    search_layout->addWidget(m_search);

    layout->addLayout(search_layout);

    m_table = new QTableWidget;
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"ID", "Name", "Price", "Notes"});
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    layout->addWidget(m_table);

    connect(m_btn_add,  &QPushButton::clicked, this, &ItemsWidget::addItem);
    connect(m_btn_edit, &QPushButton::clicked, this, &ItemsWidget::editItem);
    connect(m_btn_del,  &QPushButton::clicked, this, &ItemsWidget::deleteItem);
    connect(m_table, &QTableWidget::doubleClicked, this, &ItemsWidget::editItem);
    connect(m_search, &QLineEdit::textChanged, this, &ItemsWidget::filterItems);

    refresh();
}

void ItemsWidget::refresh() {
    m_table->setRowCount(0);

    for (const auto& it : Database::instance().getItems()) {
        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(it.id)));
        m_table->setItem(row, 1, new QTableWidgetItem(it.name));
        m_table->setItem(row, 2, new QTableWidgetItem(QString::number(it.price)));
        m_table->setItem(row, 3, new QTableWidgetItem(it.notes));
    }

    filterItems();
}

void ItemsWidget::addItem() {
    ItemDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;
    Item it = dlg.item();
    int id = Database::instance().addItem(it);
    if (id < 0) {
        QMessageBox::critical(this, "Error", Database::instance().lastError());
        return;
    }
    if (it.is_composite) {
        // Recipe is saved via setRecipes after inserting the item
    }
    refresh();
}

void ItemsWidget::editItem() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    ItemDialog dlg(this, id);
    if (dlg.exec() != QDialog::Accepted) return;
    Item it = dlg.item();
    if (!Database::instance().updateItem(it)) {
        QMessageBox::critical(this, "Error", Database::instance().lastError());
        return;
    }
    // Collect and save recipe from dialog
    QList<ItemRecipe> recipes;
    auto* recipe_table = dlg.findChild<QTableWidget*>();
    if (recipe_table && it.is_composite) {
        for (int r = 0; r < recipe_table->rowCount(); ++r) {
            auto* combo = qobject_cast<QComboBox*>(recipe_table->cellWidget(r, 0));
            auto* spin  = qobject_cast<QDoubleSpinBox*>(recipe_table->cellWidget(r, 1));
            if (combo && spin) {
                ItemRecipe recipe;
                recipe.item_id      = id;
                recipe.component_id = combo->currentData().toInt();
                recipe.quantity     = spin->value();
                recipes << recipe;
            }
        }
        Database::instance().setRecipes(id, recipes);
    } else if (!it.is_composite) {
        Database::instance().setRecipes(id, {});
    }
    refresh();
}

void ItemsWidget::deleteItem() {
    int row = m_table->currentRow();
    if (row < 0) return;
    int id = m_table->item(row, 0)->text().toInt();
    QString name = m_table->item(row, 1)->text();
    if (QMessageBox::question(this, "Confirm", QString("Delete '%1'?").arg(name))
        != QMessageBox::Yes) return;
    if (!Database::instance().deleteItem(id)) {
        QMessageBox::critical(this, "Error", Database::instance().lastError());
        return;
    }
    refresh();
}

void ItemsWidget::filterItems()
{
    QString filter = m_search->text().trimmed();

    for (int row = 0; row < m_table->rowCount(); ++row) {
        QString id   = m_table->item(row, 0)->text();
        QString name = m_table->item(row, 1)->text();

        bool match = filter.isEmpty()
                     || id.contains(filter, Qt::CaseInsensitive)
                     || name.contains(filter, Qt::CaseInsensitive);

        m_table->setRowHidden(row, !match);
    }
}
