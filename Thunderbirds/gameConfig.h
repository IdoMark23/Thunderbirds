#ifndef __GAME_CONFIG_H
#define __GAME_CONFIG_H

class GameConfig
{
public:
	enum class eKeys : char
	{
		LEFT = 'a', RIGHT = 'd', UP = 'w', DOWN = 'x',STOP='0', BIGSHIP = 'b', SMALLSHIP = 's', ESC = 27, START_GAME = '1'
		, INSTRUCTIONS_KEYS = '8', EXIT = '9'
	};

	enum class eGameObj: char
	{
		WALL = '|', FLOOR = '&', SMALLBLOCK_1 = '1', SMALLBLOCK_2 = '2', BIGBLOCK_1 = '3' , BIGBLOCK_2 = '4',
		BIGSHIP = '#', SMALLSHIP = '@', EMPTY = ' ', PORTAL = 'P', EXIT = 'U'
	};

	static constexpr char eKeysValueArr[] = { 'a', 'd','w', 'x', 'b', 's', 27, '1', '8', '9'};

	static constexpr int GAME_WIDTH = 60;
	static constexpr int GAME_HEIGHT = 15;

	static constexpr int MIN_X = 30;
	static constexpr int MIN_Y = 2;

	static constexpr int BIG_SHIP_SIZE = 4;
	static constexpr int SMALL_SHIP_SIZE = 2;

	static constexpr int GAME_TIME = 150;
	static constexpr int GAME_LIVES = 3;

	static constexpr int GAME_DATA_HEIGHT = 5;
	static constexpr int STARTING_LIVES = 3;

	static constexpr int PROMPT_X = MIN_X + (GAME_WIDTH/4);
	static constexpr int PROMPT_Y = MIN_Y + (GAME_HEIGHT / 4) + 1;
	static constexpr int PROMPT_WIDTH = GAME_WIDTH / 2;
	static constexpr int PROMPT_HEIGHT = GAME_HEIGHT / 2;
};
#endif
