#include "Grid.h"
#include "Cell.h"
#include "GameObject.h"
#include "Elevator.h"
#include "Card.h"
#include "Player.h"

Grid::Grid(Input * pIn, Output * pOut) : pIn(pIn), pOut(pOut), currPlayerNumber(0), Clipboard(NULL), endGame(false)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            CellList[i][j] = new Cell(i, j);
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i);
        PlayerList[i]->Draw(pOut);
    }
}

Grid::~Grid()
{
    delete pIn;
    delete pOut;

    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            delete CellList[i][j];
        }
    }

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        delete PlayerList[i];
    }

    if (Clipboard != nullptr)
    {
        delete Clipboard;
    }
}

Cell* Grid::AddObjectToCell(GameObject * pNewObject)
{
  
    CellPosition pos = pNewObject->GetPosition();
    CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject);
    pNewObject->SetCell(CellList[pos.VCell()][pos.HCell()]);
    return CellList[pos.VCell()][pos.HCell()];
}
GameObject* Grid::GetGameObject(const CellPosition& pos) const
{
    if (!pos.IsValidCell())
        return nullptr;

    return CellList[pos.VCell()][pos.HCell()]->GetGameObject();
}
void Grid::RemoveObjectFromCell(const CellPosition& pos, bool deleteObj)
{
    if (pos.IsValidCell())
    {
        if (deleteObj)
        {
            delete CellList[pos.VCell()][pos.HCell()]->GetGameObject();
        }
        CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL);
    }
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
    player->ClearDrawing(pOut);
    Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()];
    player->SetCell(newCell);
    player->Draw(pOut);
}

Input* Grid::GetInput() const { return pIn; }
Output* Grid::GetOutput() const { return pOut; }

void Grid::SetClipboard(Card * card) { Clipboard = card; }
Card* Grid::GetClipboard() const { return Clipboard; }

void Grid::SetEndGame(bool endGame) { this->endGame = endGame; }
bool Grid::GetEndGame() const { return endGame; }


Elevator* Grid::HasElevator(const CellPosition& pos) const
{
    GameObject * pGameObject = CellList[pos.VCell()][pos.HCell()]->GetGameObject();
    return dynamic_cast<Elevator*>(pGameObject);
}

Card* Grid::HasCard(const CellPosition& pos) const
{
    GameObject* pGameObject = CellList[pos.VCell()][pos.HCell()]->GetGameObject();
    return dynamic_cast<Card*>(pGameObject);
}

void Grid::AdvanceCurrentPlayer()
{
    currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount;
}

Player* Grid::GetCurrentPlayer() const
{
    return PlayerList[currPlayerNumber];
}

int Grid::number_of_game_obj(ObjectType ObT)
{
    int count = 0;
    if (ObT == ELEVATOR)
    {
        CellPosition pos(12);
        for (int i = 12; i < 89; i++)
        {
            if (HasElevator(pos))
            {
                count++;
            }
            pos.AddCellNum(1);
        }
    }

    else if (ObT == CARD)
    {
        CellPosition pos(2);
        for (int i = 2; i < 99; i++)
        {
            if (HasCard(pos))
            {
                count++;
            }
            pos.AddCellNum(1);
        }
    }

    return count;
}


void Grid::SaveAll(ofstream & OutFile, ObjectType ObT)
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
    {
        for (int j = 0; j < NumHorizontalCells; j++)
        {
            switch (ObT)
            {
            case ELEVATOR:
            {
                Elevator* pObj = dynamic_cast<Elevator*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            case CARD:
            {
                Card* pObj = dynamic_cast<Card*>(CellList[i][j]->GetGameObject());
                if (pObj)
                {
                    pObj->Save(OutFile);
                }
                break;
            }
            default:
                break;
            
            }
        }
    }
}

Elevator* Grid::GetNextElevator(const CellPosition & position)
{
    int startH = position.HCell();
    for (int i = position.VCell(); i >= 0; i--)
    {
        for (int j = startH; j < NumHorizontalCells; j++)
        {
            GameObject* pObj = CellList[i][j]->GetGameObject();
            Elevator* pElevator = dynamic_cast<Elevator*>(pObj);
            if (pElevator) return pElevator;
        }
        startH = 0;
    }
    return NULL;
}

void Grid::UpdateInterface() const
{
    if (UI.InterfaceMode == MODE_DESIGN)
    {
        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawCellOrCard(pOut);
            }
        }

        for (int i = NumVerticalCells - 1; i >= 0; i--)
        {
            for (int j = 0; j < NumHorizontalCells; j++)
            {
                CellList[i][j]->DrawElevator(pOut);
            }
        }

        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->Draw(pOut);
        }
    }
    else
    {
        string playersInfo = "";
        for (int i = 0; i < MaxPlayerCount; i++)
        {
            PlayerList[i]->AppendPlayerInfo(playersInfo);
            if (i < MaxPlayerCount - 1) playersInfo += ", ";
        }
        playersInfo += " | Turn = P" + to_string(currPlayerNumber);
        pOut->PrintPlayersInfo(playersInfo);
    }
}

void Grid::RedrawGrid() const
{
    for (int i = NumVerticalCells - 1; i >= 0; i--)
        for (int j = 0; j < NumHorizontalCells; j++)
            CellList[i][j]->DrawCellOrCard(pOut);

    for (int i = NumVerticalCells - 1; i >= 0; i--)
        for (int j = 0; j < NumHorizontalCells; j++)
            CellList[i][j]->DrawElevator(pOut);

    for (int i = 0; i < MaxPlayerCount; i++)
        PlayerList[i]->Draw(pOut);
}

void Grid::PrintErrorMessage(string msg)
{
    pOut->PrintMessage(msg);
    int x, y;
    pIn->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}
void Grid::Win ()const 
{
    Output* pOut = GetOutput();

    if (!GetEndGame() || currPlayerNumber != 0)
        return ;

    int winnerIndex = -1; 

    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (PlayerList[i]->GetCell()->GetCellPosition().GetCellNum() < 99)
            continue;

        if (winnerIndex == -1)
        {
            winnerIndex = i;
        }
        else if (PlayerList[i]->GetWallet() > PlayerList[winnerIndex]->GetWallet())
        {
            winnerIndex = i;
        }
        else if (PlayerList[i]->GetWallet() == PlayerList[winnerIndex]->GetWallet() &&
            PlayerList[i]->GetStep() < PlayerList[winnerIndex]->GetStep())
        {
            winnerIndex = i;
        }
    }

    if (winnerIndex != -1)
    {
       Input* pIn = GetInput();
       pOut->PrintMessage("Player number " + to_string(PlayerList[winnerIndex]->GetPlayernum()) + " won! Click to continue...");
       int x, y;
       pIn->GetPointClicked(x, y);
       pOut->ClearStatusBar();      
    }  
}
