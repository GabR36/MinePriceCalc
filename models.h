#pragma once
#include <QString>
#include <QList>

// Fonte de preço preferida para calcular o custo de um item de despesa
enum class PriceSource {
    Market,  // menor preço encontrado no mercado
    Own,     // preço calculado pela própria técnica produtora
    Recipe   // calculado a partir da receita (itens compostos)
};

inline QString priceSourceToString(PriceSource s) {
    switch (s) {
    case PriceSource::Market: return "market";
    case PriceSource::Own:    return "own";
    case PriceSource::Recipe: return "recipe";
    }
    return "market";
}

inline PriceSource priceSourceFromString(const QString& s) {
    if (s == "own")    return PriceSource::Own;
    if (s == "recipe") return PriceSource::Recipe;
    return PriceSource::Market;
}

struct Item {
    int     id              = -1;
    QString name;
    bool    is_enchanted    = false;
    QString enchantments;       // ex: "Sharpness:5,Unbreaking:3"
    int     base_item_id    = -1;
    bool    is_composite    = false;
    PriceSource preferred_price_source = PriceSource::Market;
    QString notes;
    double  price           = 0.0;
    bool    is_equipment    = false;
    int     total_uses      = -1;
};

struct ItemRecipe {
    int    id           = -1;
    int    item_id      = -1;
    int    component_id = -1;
    double quantity     = 1.0;
};

struct MarketPrice {
    int     id         = -1;
    int     item_id    = -1;
    double  price      = 0.0;
    QString updated_at;
    QString notes;
};

struct EquipmentType {
    int     id          = -1;
    QString name;
    int     item_id     = -1;   // -1 se não vinculado a item cadastrado
    int     total_uses  = 25;
    QString notes;
};

struct Technique {
    int     id          = -1;
    QString name;
    QString description;
};

struct Session {
    int     id              = -1;
    int     technique_id    = -1;
    int     duration_seconds= 0;
    QString session_date;
    QString notes;
};

struct SessionItem {
    int    id         = -1;
    int    session_id = -1;
    int    item_id    = -1;
    double quantity   = 0.0;
    bool   is_expense = false;  // true=gasto, false=ganho
};

struct SessionEquipment {
    int id                 = -1;
    int session_id         = -1;
    int equipment_type_id  = -1;
    int uses               = 1;
};

struct OwnPrice {
    int     id           = -1;
    int     item_id      = -1;
    int     technique_id = -1;
    double  price        = 0.0;
    QString calculated_at;
};

struct SellableItem {
    int     item_id;
    QString item_name;
    int     technique_id;
    QString technique_name;
    double  own_price;
    double  market_price;   // -1 se não disponível
};

// ---- Resultados de cálculo ----

struct AvgSessionItem {
    int     item_id;
    QString item_name;
    double  avg_quantity;
    bool    is_expense;
};

struct AvgEquipmentUse {
    int     equipment_type_id;
    QString equipment_name;
    int     equipment_item_id;  // item associado ao equipamento
    double  avg_uses;
};

struct AverageSession {
    int                  technique_id    = -1;
    int                  session_count   = 0;
    double               avg_duration_sec= 0.0;
    QList<AvgSessionItem>   items;
    QList<AvgEquipmentUse>  equipment_uses;
};

struct ItemPriceResult {
    int     item_id;
    QString item_name;
    double  quantity;
    double  price_per_unit;
    double  total_price;
    bool    capped_at_market;   // saturado pelo preço de mercado
    PriceSource source_used;
};

struct PriceCalculationResult {
    double total_value          = 0.0;  // avg_time * melt
    double total_expense_cost   = 0.0;
    double depreciation_cost    = 0.0;
    double remaining_value      = 0.0;
    QList<ItemPriceResult> expense_items;
    QList<ItemPriceResult> income_items;
  bool can_produce = false;
};
