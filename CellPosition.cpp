#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition () 
{
	vCell = -1; 
	hCell = -1; 
}

CellPosition::CellPosition(int a, int b)
{
	vCell = -1;
	hCell = -1;

	if (b >= UI.ToolBarHeight && b <= (UI.height - UI.StatusBarHeight))
	{
		int v = (b - UI.ToolBarHeight) / UI.CellHeight;
		int h = a / UI.CellWidth;

		SetVCell(v);
		SetHCell(h);
	}
	else if(a >= 0 && a <= 8 && b>= 0 && b <= 10 )
	{
		SetVCell(a);
		SetHCell(b);
	}
}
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


	if ((GetCellNum() + addedNum) > 99)
	{
		newnum = 99;
	}
	if (newnum < 1) newnum = 1;

	*this = GetCellPositionFromNum(newnum);


}
