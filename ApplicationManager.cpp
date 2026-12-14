#include "ApplicationManager.h"
#include "Grid.h"
#include "GameObject.h"
#include "Card.h"
// Actions Includes
#include "AddElevatorAction.h"
#include "AddCardAction.h"
#include "EditCardAction.h"
#include "CopyCardAction.h"
#include "CutCardAction.h"
#include "PasteCardAction.h"
#include "DeleteGameObj.h"
#include "NewGame.h"
#include "SaveGrid.h"
#include "OpenGrid.h"
#include "RollDiceAction.h"
#include "input_dice_value.h"

ApplicationManager::ApplicationManager()
{
    pOut = new Output();
    pIn = pOut->CreateInput();
    pGrid = new Grid(pIn, pOut);
}

ApplicationManager::~ApplicationManager()
{
    delete pGrid;
}

Input* ApplicationManager::GetInput() const
{
    return pIn;
}
Output* ApplicationManager::GetOutput() const
{
    return pOut;
}

Grid* ApplicationManager::GetGrid() const
{
    return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
    pGrid->UpdateInterface();
}

ActionType ApplicationManager::GetUserAction() const
{
    return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
    Action* pAct = NULL;

    if (pGrid->GetClipboard() != nullptr && ActType != PASTE_CARD)
    {
        pGrid->GetOutput()->ClearStatusBar();
        pGrid->AddObjectToCell(pGrid->GetClipboard());
        pGrid->SetClipboard(nullptr);
        pGrid->UpdateInterface();
    }

    //TODO: Add a case for EACH Action type in the Design mode or Play mode, Do not add the "Cancel" action
    switch (ActType)
    {
    case ADD_ELEVATOR:
        pAct = new AddElevatorAction(this);
        break;

    case ADD_CARD:
        pAct = new AddCardAction(this);
        break;
    case TO_PLAY_MODE:
    {
        pOut->CreatePlayModeToolBar();
        break;
    }
    case TO_DESIGN_MODE:
    {
        pOut->CreateDesignModeToolBar();
        NewGame* new1 = new NewGame(this);
        new1->Execute();
        pGrid->SetClipboard(NULL);
        delete new1;
        new1 = nullptr;
        break;
    }

    case EDIT_CARD:
        pAct = new EditCardAction(this);
        break;
    
    case COPY_CARD:
        pAct = new CopyCardAction(this);
        break;

    case CUT_CARD:
        pAct = new CutCardAction(this);
        break;

    case PASTE_CARD:
        pAct = new PasteCardAction(this);
        break;

    case DELETE_GAME_OBJECT:
        pAct = new DeleteGameObj(this);
        break;

    case NEW_GAME :
        pAct = new NewGame(this);
        break;

    case SAVE_GRID :
        pAct = new SaveGrid(this);
        break;

    case OPEN_GRID :
        pAct = new OpenGrid(this);
        break;

    case ROLL_DICE:
        pAct = new RollDiceAction(this);
        break;

    case INPUT_DICE_VALUE :
        pAct = new input_dice_value(this);
        break;

    case EXIT:
        break;

    case STATUS:
        return;
    }

    if (pAct != NULL)
    {
        pAct->Execute();
        delete pAct;
        pAct = NULL;
    }
}
