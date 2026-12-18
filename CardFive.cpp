#include "CardFive.h"

CardFive::CardFive(const CellPosition& pos) : Card(pos), stepcount(0)
{
    cardNumber = 5;
}

CardFive::~CardFive()
{
}

void CardFive::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardFive: Enter number of steps to move forward...");
    stepcount = pIn->GetInteger(pOut);

    while (stepcount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        stepcount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardFive::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 5. Click to continue ...");
    pPlayer->MoveSteps(pGrid, stepcount);
    pGrid->UpdateInterface();
    pGrid->PrintErrorMessage("Card 5 executed: Moved " + to_string(stepcount) + " steps forward.");
}

Card* CardFive::Clone() const
{
    return new CardFive(*this);
}

void CardFive::Save(ofstream& OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << stepcount << endl;

}
void CardFive::Load(ifstream& InFile)
{
    InFile >> stepcount;
}
