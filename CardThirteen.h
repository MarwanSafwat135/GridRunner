#pragma once
#include "Card.h"

class CardThirteen : public Card
{
    static int price;
    static int banned_turns;
    static bool bought;
    static int owner_number;
    static bool isInitialized;
    static bool isSaved;
    static bool isLoaded;

public:
    CardThirteen(const CellPosition& pos);
    virtual ~CardThirteen();

    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    virtual Card* Clone() const override;

    bool buy_card(Grid* pGrid, Player* pPlayer);
    void change_color(Grid* pGrid, Player* pPlayer);

    static void ResetOwnership();
    static void ResetSaveFlag();
    static void ResetLoadFlag();
    static void ResetParameters();
};
