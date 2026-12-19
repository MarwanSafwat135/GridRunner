#include "CardTwelve.h"

CardTwelve::CardTwelve(const CellPosition& pos) : Card(pos)
{
    cardNumber = 12;
}

CardTwelve::~CardTwelve()
{
}

int CardTwelve::price = 0;
bool CardTwelve::bought = false;
int CardTwelve::owner_number = -1;
bool CardTwelve::isInitialized = false;
bool CardTwelve::isSaved = false;
bool CardTwelve::isLoaded = false;

void CardTwelve::ReadCardParameters(Grid* pGrid)
{
    if (isInitialized) return;

    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardTwelve: Enter the price of the card...");
    price = pIn->GetInteger(pOut);

    while (price <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        price = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
    isInitialized = true;
}

bool CardTwelve::buy_card(Grid* pGrid, Player* pPlayer)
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

void CardTwelve::change_color(Grid* pGrid, Player* pPlayer)
{
    if (bought)
    {
        UI.CardBought[1] = UI.PlayerColors[pPlayer->GetPlayernum()];
        pGrid->RedrawGrid();
    }
}

void CardTwelve::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 12. Click to continue...");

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
        pGrid->PrintErrorMessage("You reached a bought station. You will be moved to the first cell of Card 12 group. Click to continue...");

        // Find the smallest cell number containing Card 12
        CellPosition firstCell(2);
        for (int i = 2; i < 99; i++)
        {
            Card* pCard = pGrid->HasCard(firstCell);
            if (pCard != nullptr && pCard->GetCardNumber() == 12)
            {
                if (firstCell.GetCellNum() != position.GetCellNum())
                {
                    pGrid->UpdatePlayerCell(pPlayer, firstCell);
                }
                break;
            }
            firstCell.AddCellNum(1);
        }
    }
}

Card* CardTwelve::Clone() const
{
    return new CardTwelve(*this);
}

void CardTwelve::ResetOwnership()
{
    bought = false;
    owner_number = -1;
    UI.CardBought[1] = UI.CellColor_HasCard;
}

void CardTwelve::ResetSaveFlag()
{
    isSaved = false;
}

void CardTwelve::ResetLoadFlag()
{
    isLoaded = false;
    isInitialized = false;
    ResetOwnership();
}

void CardTwelve::ResetParameters()
{
    isInitialized = false;
}

void CardTwelve::Save(ofstream& OutFile)
{
    if (!isSaved)
    {
        OutFile << cardNumber << " " << position.GetCellNum() << " " << price << endl;
        isSaved = true;
    }
    else
    {
        OutFile << cardNumber << " " << position.GetCellNum() << endl;
    }
}

void CardTwelve::Load(ifstream& InFile)
{
    if (!isLoaded)
    {
        InFile >> price;
        isLoaded = true;
        isInitialized = true;
    }
}
