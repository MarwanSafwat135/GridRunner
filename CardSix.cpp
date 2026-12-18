#include "CardSix.h"

CardSix::CardSix(const CellPosition& pos) : Card(pos), stepcount(0)
{
    cardNumber = 6;
}

CardSix::~CardSix()
{
}

void CardSix::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardSix: Enter number of steps to move backward...");
    stepcount = pIn->GetInteger(pOut);

    while (stepcount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        stepcount = pIn->GetInteger(pOut);
    }

    pOut->ClearStatusBar();
}

void CardSix::Apply(Grid* pGrid, Player* pPlayer)
{
    pGrid->PrintErrorMessage("You have reached Card 6. Click to continue ...");
    pPlayer->MoveSteps(pGrid, -(stepcount));
    pGrid->UpdateInterface();
    pGrid->PrintErrorMessage("Card 6 executed: Moved " + to_string(stepcount) + " steps backward.");
}

Card* CardSix::Clone() const
{
    return new CardSix(*this);
}

void CardSix::Save(ofstream& OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << stepcount << endl;

}
void CardSix::Load(ifstream& InFile)
{
    InFile >> stepcount;
}
