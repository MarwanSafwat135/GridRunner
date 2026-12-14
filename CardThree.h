#pragma once    
#include "Card.h"
class CardThree : public Card
{

public:
    CardThree(const CellPosition& pos);
    virtual ~CardThree();

    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual Card* Clone() const override;
};
