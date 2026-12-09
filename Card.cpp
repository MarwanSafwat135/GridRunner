#include "Card.h"

Card::Card(const CellPosition& pos) : GameObject(pos)
{
}

int Card::GetCardNumber() const
{
	return cardNumber;
}

void Card::SetCardNumber(int cardnum)
{
	cardNumber = cardnum;
}

void Card::Draw(Output* pOut) const
{
	pOut->DrawCell(position, cardNumber);
}

 void Card:: ReadCardParameters(Grid* pGrid)
{

}
Card::~Card()
{
}

