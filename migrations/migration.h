#ifndef MIGRATION_H
#define MIGRATION_H

#endif // MIGRATION_H

#pragma once

#include <QSqlDatabase>

class Migration
{
public:
    virtual ~Migration() = default;

    virtual int version() const = 0;
    virtual QString name() const = 0;

    virtual bool up(QSqlDatabase &db) = 0;
};
