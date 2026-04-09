#include "point.h"
#include "gameConfig.h"
#include "general.h"
#include"boardConfig.h"
#include <iostream>
#include <Windows.h>
using namespace std;

void Point::draw()
{
	gotoxy(x, y);
	cout << (char)type;
}
void Point::drawEmpty()
{
	gotoxy(x, y);
	cout << (char)GameConfig::eGameObj::EMPTY;
}
void Point::move(GameConfig::eKeys key)
{
	switch (key)
	{
	case GameConfig::eKeys::LEFT:
		diff_x = -1;
		diff_y = 0;
		break;
	case GameConfig::eKeys::RIGHT:
		diff_x = 1;
		diff_y = 0;
		break;
	case GameConfig::eKeys::UP:
		diff_x = 0;
		diff_y = -1;
		break;
	case GameConfig::eKeys::DOWN:
		diff_x = 0;
		diff_y = 1;
		break;
	case GameConfig::eKeys::SMALLSHIP:
		diff_x = 0;
		diff_y = 0;
		break;
	case GameConfig::eKeys::BIGSHIP:
		diff_x = 0;
		diff_y = 0;
		break;
	}

	x += diff_x;
	y += diff_y;
	
	checkPortalMove();
}

void Point::checkPortalMove()
{
	if ((x>= BoardConfig::PORTAL1_X_START)&&(x <= BoardConfig::PORTAL1_X_END)&&(y== BoardConfig::PORTAL1_Y))
	{
		x = BoardConfig::PORTAL2_X_START+(x%BoardConfig::PORTAL1_X_START);
	    y = BoardConfig::PORTAL2_Y+1;
	}
	else if ((x >= BoardConfig::PORTAL2_X_START) && (x <= BoardConfig::PORTAL2_X_END) && (y == BoardConfig::PORTAL2_Y))
	{
		x = BoardConfig::PORTAL1_X_START + (x % BoardConfig::PORTAL2_X_START);
		y = BoardConfig::PORTAL1_Y-1;
	}
}
