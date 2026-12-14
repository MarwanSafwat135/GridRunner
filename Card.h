#pragma once

#include "GameObject.h"
#include "Player.h"

// Base Abstract Class for all Program Cards (Card 1 to Card 13)
class Card : public GameObject
{
protected:
	int cardNumber;

public:
	Card(const CellPosition& pos);

	int GetCardNumber() const;
	void SetCardNumber(int cardnum);

	virtual void Draw(Output* pOut) const override;
	virtual Card* Clone() const = 0; //for copy action

	virtual ~Card();
	virtual void ReadCardParameters(Grid* pGrid);

};
