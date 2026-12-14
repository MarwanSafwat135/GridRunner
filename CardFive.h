#pragma once

#include "Card.h"

class CardFive : public Card
{
    int stepcount; // number of steps to move forward
public:
    CardFive(const CellPosition& pos);
    virtual ~CardFive();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone() const override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
