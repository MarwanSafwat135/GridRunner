#include "Input.h"
#include "Output.h"
#include <string>

Input::Input(window* pW)
{
	pWind = pW;
}

void Input::GetPointClicked(int& x, int& y) const
{
	pWind->WaitMouseClick(x, y);
}

string Input::GetSrting(Output* pO) const
{
	string Label;
	char Key;
	while (1)
	{
		pWind->WaitKeyPress(Key);
		if (Key == 27)	// ESCAPE
			return "";
		if (Key == 13)	// ENTER
			return Label;
		if ((Key == 8) && (Label.size() >= 1))	// BackSpace
			Label.resize(Label.size() - 1);
		else
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

int Input::GetInteger(Output* pO) const
{
	string str = GetSrting(pO);
	if (str.empty())
		return 0;

	try {
		return std::stoi(str);
	}
	catch (...) {
		return 0;
	}
}

//TODO
ActionType Input::GetUserAction() const
{
	//Complete the function

	int x = -1, y = -1;
	GetPointClicked(x, y);

	// Design Mode UI Handling
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItemOrder = (x / UI.MenuItemWidth);

			switch (ClickedItemOrder)
			{

			case ITM_EXIT: return EXIT;
			case ITM_ADD_ELEVATOR: return ADD_ELEVATOR;
			case ITM_ADD_CARD: return ADD_CARD;
			case ITM_COPY_CARD: return COPY_CARD;
			case ITM_CUT_CARD: return CUT_CARD;
			case ITM_PASTE_CARD: return PASTE_CARD;
			case ITM_EDIT_CARD: return EDIT_CARD;
			case ITM_DELETE_GAME_OBJECT: return DELETE_GAME_OBJECT;
			case ITM_SAVE_GRID: return SAVE_GRID;
			case ITM_OPEN_GRID: return OPEN_GRID;
			case ITM_CANCEL: return CANCEL;

			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;
			default: return EMPTY;
			}
		}

		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}

		return STATUS;
	}
	// Play Mode UI Handling
	else
	{
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			int ClickedItemOrder = (x / UI.MenuItemWidth);
			switch (ClickedItemOrder)
			{
			case ITM_EXIT1: return EXIT;
			case ITM_ROLL_DICE1: return ROLL_DICE;
			case ITM_INPUT_DICE_VALUE1: return INPUT_DICE_VALUE;
			case ITM_NEW_GAME1: return NEW_GAME;
			case ITM_SWITCH_TO_DESIGN_MODE1: return TO_DESIGN_MODE;
			default: return EMPTY;
			}

		}
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}



		return STATUS;
	}
}

//TODO
CellPosition Input::GetCellClicked() const
{
	int x, y;
	pWind->WaitMouseClick(x, y);

	CellPosition cellPos;
	if (y >= UI.ToolBarHeight && y < UI.height - UI.StatusBarHeight && x >= 0 && x < UI.width)
	{
		int vCell = (y - UI.ToolBarHeight) / UI.CellHeight;
		int hCell = x / UI.CellWidth;
		cellPos.SetVCell(vCell);
		cellPos.SetHCell(hCell);
	}
	else
	{
		cellPos.SetVCell(-1);
		cellPos.SetHCell(-1);
	}

	//Complete the function

	return cellPos;
}

//new complete the function according to your cancel icon place
bool Input:: IsCancel(int x, int y) const
{

	if (y >= 0 && y < UI.ToolBarHeight)
	{
		int ClickedItemOrder = (x / UI.MenuItemWidth);
		if(ClickedItemOrder==ITM_CANCEL)
		return true;
	}
	return false;
}