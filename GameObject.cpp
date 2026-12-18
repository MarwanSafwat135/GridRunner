#include "GameObject.h"

GameObject::GameObject(const CellPosition& pos)
{
    position = pos;
}

Cell* GameObject::GetCell() const
{
    return gameObjectCell;
}
void GameObject::SetCell(Cell* cell)
{
    gameObjectCell = cell;
}
CellPosition GameObject::GetPosition() const
{
    return position;
}
void GameObject::SetPosition(const CellPosition& pos)
{
    position = pos;
}

GameObject::~GameObject()
{
}
