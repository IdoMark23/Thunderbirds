#ifndef __POINT__
#define __POINT__
#include "gameConfig.h"

class Point
{

	int x;
	int y;
	int diff_x;
	int diff_y;
	GameConfig::eGameObj type;

public:
	void init(int x, int y, GameConfig::eGameObj wanted_type = GameConfig::eGameObj::EMPTY, int diffX = 0, int diffY = 0)
	{ this->x = x; this->y = y; this->type = wanted_type; this->diff_x = diffX; this->diff_y = diffY; };
	void draw();
	void drawEmpty();
	void move(GameConfig::eKeys key);
	void checkPortalMove();
	int getX() { return x; };
	int getY() { return y; };
	GameConfig::eGameObj getType() { return type; };

};

#endif
