#include "migration001createtables.h"
#include <QSqlQuery>
#include <QSqlError>

int Migration001CreateTables::version() const
{
    return 1;
}

QString Migration001CreateTables::name() const
{
    return "Create tables";
}

bool Migration001CreateTables::up(QSqlDatabase &db)
{
    QSqlQuery q(db);
    auto exec = [&](const QString& sql) {
        if (!q.exec(sql)) {
            m_last_error = q.lastError().text();
            qWarning() << "SQL error:" << m_last_error << "\nQuery:" << sql;
            return false;
        }
        return true;
    };

    return exec(R"(
        CREATE TABLE IF NOT EXISTS settings (
            key   TEXT PRIMARY KEY,
            value TEXT NOT NULL
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS items (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            is_enchanted INTEGER NOT NULL DEFAULT 0,
            enchantments TEXT NOT NULL DEFAULT '',
            base_item_id INTEGER DEFAULT NULL REFERENCES items(id) ON DELETE SET NULL,
            is_composite INTEGER NOT NULL DEFAULT 0,
            preferred_price_source TEXT NOT NULL DEFAULT 'market',
            notes TEXT NOT NULL DEFAULT '',
            price REAL,
            is_equipment INTEGER DEFAULT 0,
            total_uses INTEGER DEFAULT 25
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS item_recipes (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            item_id INTEGER NOT NULL REFERENCES items(id) ON DELETE CASCADE,
            component_id INTEGER NOT NULL REFERENCES items(id),
            quantity REAL NOT NULL
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS market_prices (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            item_id INTEGER NOT NULL UNIQUE REFERENCES items(id) ON DELETE CASCADE,
            price REAL NOT NULL,
            updated_at TEXT NOT NULL DEFAULT (datetime('now')),
            notes TEXT NOT NULL DEFAULT ''
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS equipment_types (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            item_id INTEGER DEFAULT NULL REFERENCES items(id) ON DELETE SET NULL,
            total_uses INTEGER NOT NULL DEFAULT 25,
            notes TEXT NOT NULL DEFAULT ''
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS techniques (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            name TEXT NOT NULL,
            description TEXT NOT NULL DEFAULT ''
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS sessions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            technique_id INTEGER NOT NULL REFERENCES techniques(id) ON DELETE CASCADE,
            duration_seconds INTEGER NOT NULL,
            session_date TEXT NOT NULL DEFAULT (datetime('now')),
            notes TEXT NOT NULL DEFAULT ''
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS session_items (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            session_id INTEGER NOT NULL REFERENCES sessions(id) ON DELETE CASCADE,
            item_id INTEGER NOT NULL REFERENCES items(id),
            quantity REAL NOT NULL,
            is_expense INTEGER NOT NULL DEFAULT 0
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS session_equipment (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            session_id INTEGER NOT NULL REFERENCES sessions(id) ON DELETE CASCADE,
            equipment_type_id INTEGER NOT NULL REFERENCES equipment_types(id),
            uses INTEGER NOT NULL DEFAULT 1
        )
    )") && exec(R"(
        CREATE TABLE IF NOT EXISTS own_prices (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            item_id INTEGER NOT NULL UNIQUE REFERENCES items(id) ON DELETE CASCADE,
            technique_id INTEGER NOT NULL REFERENCES techniques(id) ON DELETE CASCADE,
            price REAL NOT NULL,
            calculated_at TEXT NOT NULL DEFAULT (datetime('now'))
        )
    )");
}
