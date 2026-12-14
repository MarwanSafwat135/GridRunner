#pragma once
#include "Card.h"
class CardTen : public Card
{
public:
    CardTen(const CellPosition& pos);
    virtual ~CardTen();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;

    void Calculate_average(Grid* pGrid, Player* pPlayer);
    virtual Card* Clone() const override;
};

