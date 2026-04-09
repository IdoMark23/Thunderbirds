#include "block.h"
#include "gameConfig.h"
#include "point.h"

void Block::init(int x , int y , GameConfig::eGameObj wanted_type)
{
	this->type = wanted_type;

	if ((wanted_type == GameConfig::eGameObj::BIGBLOCK_1)||(wanted_type == GameConfig::eGameObj::BIGBLOCK_2))
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				body[i][j].init(x + j, y + i,wanted_type);
				body[i][j].draw();
			}
		}
	}
	else //small block
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				body[i][j].init(x + j, y + i,wanted_type);
				body[i][j].draw();
			}
		}
	}

}
	
void Block::move(GameConfig::eKeys direction)
{
	//big block
	if ((this->type == GameConfig::eGameObj::BIGBLOCK_1) || (this->type == GameConfig::eGameObj::BIGBLOCK_2))
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				body[i][j].drawEmpty();
				body[i][j].move(direction);
			}
		}

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				body[i][j].draw();
			}
		}
	}
	else//small block
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				body[i][j].drawEmpty();
				body[i][j].move(direction);
			}
		}

		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				body[i][j].draw();
			}
		}
	}
	
}
