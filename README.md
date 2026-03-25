# MinePriceCalc

Calculadora de preços de produção para itens de Minecraft. Registra sessões de farm/craft, calcula o custo de produção de cada item via rateio proporcional e compara com os preços de mercado para identificar o que vale a pena vender.

## Funcionalidades

### Itens
Cadastro de itens com suporte a:
- Itens normais e encantados (com vínculo ao item base)
- Itens compostos (fabricados a partir de outros itens)
- Receita de fabricação (ingredientes e quantidades)
- Fonte de preço preferida: mercado, preço próprio ou receita

### Preços de Mercado
Registro manual do preço de mercado de cada item, com data de atualização e observações.

### Equipamentos
Cadastro de equipamentos com total de usos (durabilidade). Usado para calcular a depreciação por sessão.

### Técnicas
Cada técnica representa um método de farm ou craft (ex: mineração, pesca, blaze farm). O valor de **melt** — valor gerado por hora de trabalho — é configurado globalmente na aba de Técnicas e usado por todas elas.

### Sessões
Registro de sessões de jogo por técnica, com:
- Duração
- Itens ganhos (ganhos) e consumidos (despesas)
- Equipamentos utilizados (usos por sessão)

### Calculadora
Calcula os preços de produção de uma técnica a partir da média das sessões registradas:

1. **Valor total** = tempo médio × melt global
2. **Custo das despesas** = soma dos itens consumidos × preço efetivo
3. **Depreciação** = desgaste médio dos equipamentos × (preço / total de usos)
4. **Valor restante** = valor total − despesas − depreciação
5. O valor restante é distribuído entre os itens ganhos via **rateio proporcional**, com saturação no preço de mercado (nenhum item recebe preço sugerido maior que o mercado)

Preços próprios calculados podem ser salvos e usados como custo de insumo em outras técnicas. Uma técnica nunca usa os próprios preços calculados como insumo de si mesma (sem circularidade).

### Lista de Venda
Exibe os itens com preço próprio salvo que **podem ser vendidos com lucro** (preço de produção ≤ preço de mercado). Atualiza automaticamente ao salvar preços na Calculadora.

## Dependências

- Qt 6 (Core, Gui, Widgets, Sql)
- CMake 3.16+
- Compilador C++17
- SQLite (incluído no Qt)

## Compilação

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

O banco de dados (`minepricecalc.db`) é criado automaticamente na mesma pasta do executável na primeira execução.

## Estrutura do projeto

| Arquivo | Descrição |
|---|---|
| `models.h` | Structs de dados (Item, Session, Technique, etc.) |
| `database.h/cpp` | Acesso ao banco SQLite, cálculos |
| `mainwindow.h/cpp` | Janela principal com abas |
| `itemswidget` | Aba de cadastro de itens |
| `marketpriceswidget` | Aba de preços de mercado |
| `equipmentwidget` | Aba de equipamentos |
| `techniqueswidget` | Aba de técnicas |
| `sessionswidget` | Aba de sessões |
| `calculatorwidget` | Aba da calculadora de preços |
| `selllistwidget` | Aba da lista de venda |
