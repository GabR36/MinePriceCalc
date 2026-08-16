#ifndef MIGRATION__1CREATETABLES_H
#define MIGRATION__1CREATETABLES_H

#endif // MIGRATION__1CREATETABLES_H

#pragma once

#include "migration.h"

class Migration001CreateTables : public Migration
{
public:
    int version() const override;
    QString name() const override;
    bool up(QSqlDatabase &db) override;
private:
    QString      m_last_error;
};
