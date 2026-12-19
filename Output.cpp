#include "Output.h"
#include "Input.h"
#include <fstream>
#include <iostream>

Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1225;
	UI.height = 610;
	UI.wx = 20;
	UI.wy = 20;

	UI.CellWidth = (UI.width - 15) / NumHorizontalCells;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	// Dark Cyberpunk Theme Palette
	UI.MsgColor = GOLD;
	UI.PlayerInfoColor = LIGHTBLUE;

	UI.ToolBarColor = BLACK;
	UI.StatusBarColor = DARKGRAY;

	UI.GridLineColor = DARKCYAN;

	UI.CellColor_NoCard = BLACK;
	UI.CellNumFont = 12;
	UI.CellNumColor = LIGHTCYAN;

	UI.CellColor_HasCard = DARKBLUE;
	for (int i = 0; i < 3; i++)
		UI.CardBought[i] = UI.CellColor_HasCard;
	UI.CardNumFont = 24;
	UI.CardNumColor = YELLOW;



	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight - 5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = GREEN;
	UI.PlayerColors[1] = RED;
	UI.PlayerColors[2] = YELLOW;
	UI.PlayerColors[3] = MAGENTA;

	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy);
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{
	return new window(w, h, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}
//TODO
int Output::GetCellStartX(const CellPosition& cellPos) const
{
	int x = cellPos.HCell() * UI.CellWidth;
	return x;
}
//TODO
int Output::GetCellStartY(const CellPosition& cellPos) const
{
	int x = UI.ToolBarHeight + (cellPos.VCell() * UI.CellHeight);
	return x;
}

//TODO
void Output::DrawCardNumber(const CellPosition& cellPos, int cardNum) const
{
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.CardNumColor);
	pWind->SetFont(UI.CardNumFont, BOLD | ITALICIZED, BY_NAME, "Arial");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cardNum);

	int x = cellStartX + (UI.CellWidth - w) / 2;
	int y = cellStartY + (UI.CellHeight - h) / 2;

	pWind->DrawInteger(x, y, cardNum);
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

//TODO
void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];

	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	MenuItemImages[ITM_ADD_ELEVATOR] = "images\\Menu_Elevator.jpg";
	MenuItemImages[ITM_ADD_CARD] = "images\\Menu_Card.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\CopyCard(1).jpg";
	MenuItemImages[ITM_EDIT_CARD] = "images\\EditCard(1).jpg";
	MenuItemImages[ITM_CUT_CARD] = "images\\CutCard(1).jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\PasteCard(1).jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\SaveGrid(1).jpg";
	MenuItemImages[ITM_DELETE_GAME_OBJECT] = "images\\DeleteObject(1).jpg";
	MenuItemImages[ITM_OPEN_GRID] = "images\\OpenGrid(1).jpg";
	MenuItemImages[ITM_CANCEL] = "images\\CancelAction.jpg";


	for (int i = 0; i < DESIGN_ITM_COUNT; i++)
	{
		std::ifstream f(MenuItemImages[i], std::ios::binary);
		if (!f.good())
			std::cout << "MISSING: " << MenuItemImages[i] << std::endl;
	}

	for (int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

//TODO
void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();
	string MenuItemImages[PLAY_ITM_COUNT];
	MenuItemImages[ITM_EXIT1] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE1] = "images\\Menu_SwitchToGrid.jpg";
	MenuItemImages[ITM_ROLL_DICE1] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_NEW_GAME1] = "images\\NewGame(1).jpg";
	MenuItemImages[ITM_INPUT_DICE_VALUE1] = "images\\add_dice_value.jpg";



	for (int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

void Output::PrintMessage(string msg) const
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//TODO
void Output::PrintPlayersInfo(string info)
{

	int startX = UI.width - (info.length() * 9);
	//int startX = PLAY_ITM_COUNT * UI.MenuItemWidth;

	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(startX, 0, UI.width, UI.ToolBarHeight);
	pWind->SetPen(UI.MsgColor);
	pWind->DrawString(startX + 10, UI.ToolBarHeight / 4, info);
}

void Output::DrawCell(const CellPosition& cellPos, int cardNum) const
{
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	if (cardNum == -1)
		pWind->SetBrush(UI.CellColor_NoCard);
	else if(cardNum == 11 || cardNum == 12 || cardNum == 13)
		pWind->SetBrush(UI.CardBought[cardNum - 11]);
	else
		pWind->SetBrush(UI.CellColor_HasCard);
	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	//TODO uncomment the code
	if (cardNum != -1)
		DrawCardNumber(cellPos, cardNum);

}

//TODO DrawPlayer as small circle
void Output::DrawPlayer(const CellPosition& cellPos, int playerNum, color playerColor) const
{
	int x = GetCellStartX(cellPos);
	int y = GetCellStartY(cellPos);

	pWind->SetPen(playerColor);
	pWind->SetBrush(playerColor);


	int radius = UI.CellHeight / 6;
	int centerX = x + radius + 5 + (playerNum % 2) * (2 * radius + 4);
	int centerY = y + radius + 5 + (playerNum / 2) * (2 * radius + 4);

	pWind->DrawCircle(centerX, centerY, radius);
}

//TODO DrawElevator using an image

void Output::DrawElevator(const CellPosition& elevCell) const
{
	int startx = GetCellStartX(elevCell);
	int starty = GetCellStartY(elevCell);
	pWind->DrawImage("images\\Menu_Elevator.jpg", startx, starty, UI.ElevatorXOffset, UI.ElevatorYOffset);

}

Output::~Output()
{
	delete pWind;
}
