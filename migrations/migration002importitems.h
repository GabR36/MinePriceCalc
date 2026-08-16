#ifndef MIGRATION__2IMPORTITEMS_H
#define MIGRATION__2IMPORTITEMS_H

#endif // MIGRATION__2IMPORTITEMS_H

#pragma once

#include "migration.h"

class Migration002ImportItems : public Migration
{
public:
    int version() const override;
    QString name() const override;
    bool up(QSqlDatabase &db) override;
};
