#include "migration002importitems.h"
#include <QFile>
#include <QSqlQuery>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>


int Migration002ImportItems::version() const
{
    return 2;
}

QString Migration002ImportItems::name() const
{
    return "Import minecraft items";
}

bool Migration002ImportItems::up(QSqlDatabase &db)
{
    QFile file(":mc-items.json");

    if (!file.open(QIODevice::ReadOnly))
        return false;

    auto document = QJsonDocument::fromJson(file.readAll());

    auto values = document.object()["values"].toArray();

    QSqlQuery query(db);

    query.prepare(
        "INSERT OR IGNORE INTO items(name) VALUES(?)");

    for (auto value : values)
    {
        QString name = value.toString();

        name.remove(0, QString("minecraft:").length());

        query.addBindValue(name);

        if (!query.exec())
            return false;
    }

    return true;
}
