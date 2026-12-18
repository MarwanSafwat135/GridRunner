#pragma once
#include "Card.h"
class CardNine : public Card
{
    int amount_to_steal;
public:
    CardNine(const CellPosition& pos);
    virtual ~CardNine();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual Card* Clone() const override;
    
    void Calculate_amount(Grid* pGrid, Player* pPlayer); //calculate the amount stolen from all players
};

