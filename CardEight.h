#pragma once
#include "Card.h"
class CardEight : public Card
{
    int player_number;
public:
    CardEight(const CellPosition& pos);
    virtual ~CardEight();

    virtual void ReadCardParameters(Grid* pGrid) override;
    void Read_Player(Grid* pGrid); //Get the player number to freeze him
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual Card* Clone() const override;

    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};

