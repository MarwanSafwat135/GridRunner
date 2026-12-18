#pragma once    
#include "Card.h"
class CardFour : public Card
{

public:
    CardFour(const CellPosition& pos);
    virtual ~CardFour();


    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone() const override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
