#include "CardEleven.h"

CardEleven::CardEleven(const CellPosition& pos) : Card(pos)
{
	cardNumber = 11;
}

CardEleven::~CardEleven()
{
}

int CardEleven::price = 0;
int CardEleven::Fees = 0;
bool CardEleven::bought = false;
int CardEleven::owner_number = -1;
bool CardEleven::isInitialized = false;
bool CardEleven::isSaved = false;
bool CardEleven::isLoaded = false;

void CardEleven::ReadCardParameters(Grid* pGrid)
{
    if (isInitialized) return;
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardEleven: Enter the price of the card...");
    price = pIn->GetInteger(pOut);

    while (price <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        price = pIn->GetInteger(pOut);
    }
    pOut->PrintMessage("New CardEleven: Enter the Fees paid...");
    Fees = pIn->GetInteger(pOut);

    while (Fees <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        Fees = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
    isInitialized = true;
}

bool CardEleven::buy_card(Grid* pGrid, Player* pPlayer)
{
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    string choice;
    pOut->PrintMessage("you have reached a station. Do you want to buy it? y/n");
    choice = pIn->GetSrting(pOut);
    while (!bought)
    {
        if (choice == "y" || choice == "Y")
        {
            if (pPlayer->GetWallet() >= price)
            {
                pPlayer->SetWallet(pPlayer->GetWallet() - price);
                pGrid->PrintErrorMessage("Station is bought!, the price is deducted from your wallet. Click to continue...");
                owner_number = pPlayer->GetPlayernum();
                bought = true;
                return true;
            }
            else
            {
                pGrid->PrintErrorMessage("You don't have enough coins in your wallet, click to continue...");
                return false;
            }
        }
        else if (choice == "n" || choice == "N")
        {
            pGrid->PrintErrorMessage("You refused to buy the station, click to continue...");
            return false;
        }
        else
        {
            pOut->PrintMessage("Invalid input! Enter y/n only...");
            choice = pIn->GetSrting(pOut);
        }
    }
}

void CardEleven::change_color(Grid* pGrid, Player* pPlayer)
{
    if (bought)
    {
        UI.CardBought[0] = UI.PlayerColors[pPlayer->GetPlayernum()];
        pGrid->RedrawGrid();
    }
}

void CardEleven::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 11. Click to continue ...");
    if (!bought)
    {
        if (buy_card(pGrid, pPlayer))
        {
            change_color(pGrid, pPlayer);
            return;
        }
        else
        {
            return;
        }
    }
    if (bought && pPlayer->GetPlayernum() != owner_number)
    {
        pGrid->PrintErrorMessage("You reached a bought station. You will pay the fees to the owner");
        int deduction;
        if (pPlayer->GetWallet() >= Fees)
        {
            deduction = Fees;
        }
        else
        {
            deduction = pPlayer->GetWallet();
        }
        pPlayer->SetWallet(pPlayer->GetWallet() - deduction);
        int count = 0;
        while (pPlayer->GetPlayernum() != owner_number)
        {
            pGrid->AdvanceCurrentPlayer();
            pPlayer = pGrid->GetCurrentPlayer();
            count++;
        }
        pPlayer->SetWallet(pPlayer->GetWallet() + deduction);
        for (int i = 0; i < (4 - count); i++)
        {
            pGrid->AdvanceCurrentPlayer();
        }
        pPlayer = pGrid->GetCurrentPlayer();
    }


}

Card* CardEleven::Clone() const
{
	return new CardEleven(*this);
}

void CardEleven::ResetOwnership()
{
    bought = false;
    UI.CardBought[0] = UI.CellColor_HasCard;
    owner_number = -1;
}

void CardEleven::ResetSaveFlag()
{
    isSaved = false;
}

void CardEleven::ResetLoadFlag()
{
    isLoaded = false;
    isInitialized = false;
    ResetOwnership();
}

void CardEleven::ResetParameters()
{
    isInitialized = false;
}

void CardEleven::Save(ofstream& OutFile)
{
    if (!isSaved)
    {
        OutFile << cardNumber << " " << position.GetCellNum() << " " << price << " " << Fees << endl;
        isSaved = true;
    }
    else
    {
        OutFile << cardNumber << " " << position.GetCellNum() << endl;
    }
}

void CardEleven::Load(ifstream& InFile)
{
    
    if (!isLoaded)
    {
        InFile >> price >> Fees;
        isLoaded = true;
        isInitialized = true; 
    }

}
