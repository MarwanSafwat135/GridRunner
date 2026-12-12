#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition (int v, int h)
{ 
	vCell = -1; 
	hCell = -1; 

	SetVCell(v);
	SetHCell(h);
}
//new
//CellPosition::CellPosition(int x, int y)
//{
//
//	if (y >= UI.ToolBarHeight && y <= (UI.height - UI.StatusBarHeight))
//	{
//		int v = (y - UI.ToolBarHeight) / UI.CellHeight;
//		int h = x / UI.CellWidth;
//
//		SetVCell(v);
//		SetHCell(h);
//	}
//}
//new
CellPosition::CellPosition(const CellPosition& other)
{
	this->SetHCell(other.hCell);
	this->SetVCell(other.vCell);
}

CellPosition::CellPosition (int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

//TODO
bool CellPosition::SetVCell(int v)
{

	if (v < 0 || v > 8) { return false; }

	vCell = v;
	return true;

}

//TODO
bool CellPosition::SetHCell(int h)
{
	if (h < 0 || h > 10) { return false; }

	hCell = h;
	return true;

}

int CellPosition::VCell() const
{
	return vCell;
}

int CellPosition::HCell() const
{
	return hCell;
}

//TODO
bool CellPosition::IsValidCell() const
{

	if (hCell < 0 || hCell > 10 || vCell < 0 || vCell > 8) return false;

	return true;
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//TODO
int CellPosition::GetCellNumFromPosition(const CellPosition& cellPosition)
{
	if (cellPosition.IsValidCell() == false)
		return -1;
	int x = (8 - cellPosition.VCell()) * 11 + 1 + cellPosition.HCell();

	return x;
}


//TODO
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	CellPosition cellPos(0, 0);


	int h = (cellNum - 1) % 11;


	int v = 8 - ((cellNum - 1) / 11);

	cellPos.SetHCell(h);
	cellPos.SetVCell(v);

	return cellPos;
}

//TODO
void CellPosition::AddCellNum(int addedNum)
{
	int newnum = GetCellNum() + addedNum;

	*this = GetCellPositionFromNum(newnum);



}
