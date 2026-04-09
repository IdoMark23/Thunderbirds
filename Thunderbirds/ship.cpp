#include "ship.h"

void Ship::init(int x, int y, GameConfig::eGameObj wanted_type)
{
	type = wanted_type;
	if (wanted_type == GameConfig::eGameObj::BIGSHIP)
	{
		size = GameConfig::eKeys::BIGSHIP;
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				body[i][j].init(x + j , y + i, GameConfig::eGameObj::BIGSHIP);
				body[i][j].draw();
			}
		}
	}
	else //small ship
	{
		size = GameConfig::eKeys::SMALLSHIP;
		for (int i = 0; i < 2; i++)
		{
			body[0][i].init(x + i , y, GameConfig::eGameObj::SMALLSHIP);
			body[0][i].draw();
		}
		
	}
}

void Ship::move(GameConfig::eKeys direction)
{
	if (type == GameConfig::eGameObj::BIGSHIP) {
		for (int i =0; i < 2; i++)
		{
			for (int j =0; j < 2 ; j++)
			{ 
				body[i][j].drawEmpty();
				body[i][j].move(direction);
			}
		}

		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				body[i][j].draw();
			}
		}
	}
	else {
		for (int i = 0; i < 2; i++)
		{
			body[0][i].drawEmpty();
			body[0][i].move(direction);
		}
		for (int i = 0; i < 2; i++)
		{
			body[0][i].draw();
		}
	}
}

void Ship::clear()
{
	if (type == GameConfig::eGameObj::BIGSHIP)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				body[i][j].drawEmpty();
			}
		}
	}
	else //small ship
	{
		size = GameConfig::eKeys::SMALLSHIP;
		for (int i = 0; i < 2; i++)
		{
			body[0][i].drawEmpty();
		}

	}
}