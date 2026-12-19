#include "CardThirteen.h"

CardThirteen::CardThirteen(const CellPosition& pos) : Card(pos)
{
    cardNumber = 13;
}

CardThirteen::~CardThirteen()
{
}

int CardThirteen::price = 0;
int CardThirteen::banned_turns = 0;
bool CardThirteen::bought = false;
int CardThirteen::owner_number = -1;
bool CardThirteen::isInitialized = false;
bool CardThirteen::isSaved = false;
bool CardThirteen::isLoaded = false;

void CardThirteen::ReadCardParameters(Grid* pGrid)
{
    if (isInitialized) return;

    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardThirteen: Enter the price of the card...");
    price = pIn->GetInteger(pOut);

    while (price <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        price = pIn->GetInteger(pOut);
    }

    pOut->PrintMessage("New CardThirteen: Enter the number of turns to ban...");
    banned_turns = pIn->GetInteger(pOut);

    while (banned_turns <= 0)
    {
        pOut->PrintMessage("Invalid number! Enter a positive integer value...");
        banned_turns = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
    isInitialized = true;
}

bool CardThirteen::buy_card(Grid* pGrid, Player* pPlayer)
{
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    if (pPlayer->GetWallet() < price)
    {
        pGrid->PrintErrorMessage("You don't have enough coins to buy this station. Click to continue...");
        return false;
    }

    pOut->PrintMessage("You have reached a station. Do you want to buy it? y/n");
    string choice = pIn->GetSrting(pOut);

    while (true)
    {
        if (choice == "y" || choice == "Y")
        {
            pPlayer->SetWallet(pPlayer->GetWallet() - price);
            owner_number = pPlayer->GetPlayernum();
            bought = true;
            pGrid->PrintErrorMessage("Station is bought! The price is deducted from your wallet. Click to continue...");
            return true;
        }
        else if (choice == "n" || choice == "N")
        {
            pGrid->PrintErrorMessage("You refused to buy the station. Click to continue...");
            return false;
        }
        else
        {
            pOut->PrintMessage("Invalid input! Enter y/n only...");
            choice = pIn->GetSrting(pOut);
        }
    }
    return false;
}

void CardThirteen::change_color(Grid* pGrid, Player* pPlayer)
{
    if (bought)
    {
        UI.CardBought[2] = UI.PlayerColors[pPlayer->GetPlayernum()];
        pGrid->RedrawGrid();
    }
}

void CardThirteen::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 13. Click to continue...");

    if (!bought)
    {
        if (buy_card(pGrid, pPlayer))
        {
            change_color(pGrid, pPlayer);
        }
        return;
    }

    if (bought && pPlayer->GetPlayernum() != owner_number)
    {
        pGrid->PrintErrorMessage("You reached a bought station. You will lose " + to_string(banned_turns) + " execution turn(s). Click to continue...");
        pPlayer->BannedTurns(banned_turns);
    }
}

Card* CardThirteen::Clone() const
{
    return new CardThirteen(*this);
}

void CardThirteen::ResetOwnership()
{
    bought = false;
    owner_number = -1;
    UI.CardBought[2] = UI.CellColor_HasCard;
}

void CardThirteen::ResetSaveFlag()
{
    isSaved = false;
}

void CardThirteen::ResetLoadFlag()
{
    isLoaded = false;
    isInitialized = false;
    ResetOwnership();
}

void CardThirteen::ResetParameters()
{
    isInitialized = false;
}

void CardThirteen::Save(ofstream& OutFile)
{
    if (!isSaved)
    {
        OutFile << cardNumber << " " << position.GetCellNum() << " " << price << " " << banned_turns << endl;
        isSaved = true;
    }
    else
    {
        OutFile << cardNumber << " " << position.GetCellNum() << endl;
    }
}

void CardThirteen::Load(ifstream& InFile)
{
    if (!isLoaded)
    {
        InFile >> price >> banned_turns;
        isLoaded = true;
        isInitialized = true;
    }
}
