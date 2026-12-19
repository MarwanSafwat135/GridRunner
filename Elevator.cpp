#include "Elevator.h"
#include "Player.h"
#include <cstdlib>
#include <fstream>
Elevator::Elevator(const CellPosition& elevatorPos)
    : GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell* [4];
    actualNumofConnectedElevators = 0;
    gameObjectCell = NULL;
} 

Elevator::~Elevator()
{
    delete[] targetElevatorsCells;
}

void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (c == nullptr || actualNumofConnectedElevators >= 4)
        return;

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == c)
            return;
    }

    targetElevatorsCells[actualNumofConnectedElevators] = c;
    actualNumofConnectedElevators++;
}

void Elevator::Draw(Output* pOut) const
{
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        Elevator* pTarget = dynamic_cast<Elevator*>(targetElevatorsCells[i]->GetGameObject());
        if (pTarget == nullptr)
            continue;

        if (gameObjectCell != nullptr)
            pTarget->AddTargetElevatorCell(gameObjectCell);

        for (int j = 0; j < actualNumofConnectedElevators; j++)
        {
            if (i == j)
                continue;
            pTarget->AddTargetElevatorCell(targetElevatorsCells[j]);
        }
    }
}
void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    ///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
    // Check Elevator Rules in phase 1 Document 
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    // == Here are some guideline steps (numbered below) to implement this function ==
    
    // 1- Print a message "You have reached a Elevator. Click to continue ..." and wait mouse click
    pOut->PrintMessage("You have reached an Elevator. Click to continue ...");
    int x, y; 
    pIn->GetPointClicked(x, y);
    if (actualNumofConnectedElevators <= 0) 
        return;

    int random = rand() % actualNumofConnectedElevators;
    // 2- Apply the Elevator's effect by moving the player to the exit elevator Cell Position
    Cell* chosenCell = targetElevatorsCells[random];
    //  --> Randomly pick one connected exit elevator      
    if (pPlayer->GetCell()->GetCellPosition().GetCellNum() > chosenCell->GetCellPosition().GetCellNum()) // <--- تعديل
    {
            if (pPlayer->GetWallet() >= 20) {
                pOut->PrintMessage("Downward Elevator! Pay 20 coins to stay? Write yes or no:");
                string s = pIn->GetSrting(pOut);

                while (s != "no" && s != "NO" && s != "No" && s != "Yes" && s != "YES" && s != "yes")
                {
                    pOut->PrintMessage("Invalid input! Please type 'yes' or 'no' to continue...");
                    s = pIn->GetSrting(pOut);
                }

                if (s == "yes" || s == "YES" || s == "Yes") {
                    chosenCell = pPlayer->GetCell();          
                    pPlayer->SetWallet(pPlayer->GetWallet() - 20);
                }
            }
    }
    //  --> Apply Downward Bypass Fee Rule (20 coins) if the player has coins >= 20, if he refuses
    pGrid->UpdatePlayerCell(pPlayer, chosenCell->GetCellPosition());
    //      to apply the rule or he does not have enough coins, move him to the downward exit elevator.
    //  --> Apply the actual Mmvement to the chosen exit elevator cell grid.
    //
    // Review the "pGrid" functions and decide which function can be used for that
    pOut->ClearStatusBar();
}
void Elevator::Save(ofstream& OutFile)
{
    if (gameObjectCell == nullptr)
        return;

    int startCellNum = gameObjectCell->GetCellPosition().GetCellNum();
    OutFile << startCellNum << " " << actualNumofConnectedElevators;

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] != nullptr)
        {
            OutFile << " " << targetElevatorsCells[i]->GetCellPosition().GetCellNum();
        }
    }

    OutFile << endl;
}
void Elevator::Load(ifstream& InFile)
{
    
        int startCellNum;
        int numConnected;

        InFile >> startCellNum >> numConnected;

        for (int i = 0; i < numConnected; i++)
        {
            int targetCellNum;
            InFile >> targetCellNum;

        }
    
}

int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

const Cell* const* Elevator::getTargetElevatorsCells() const
{
    return targetElevatorsCells;
}

//TODO: Complete all other class functions
