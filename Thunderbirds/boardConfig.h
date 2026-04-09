#ifndef __BOARD_CONFIG_H
#define __BOARD_CONFIG_H

class BoardConfig
{
public:
	//WALLS:
	static constexpr int WALL1_X = 83;
	static constexpr int WALL1_Y_START = 3;
	static constexpr int WALL1_Y_END = 5;

	static constexpr int WALL2_X = 75;
	static constexpr int WALL2_Y_START = 3;
	static constexpr int WALL2_Y_END = 4;

	static constexpr int WALL3_X = 40;
	static constexpr int WALL3_Y_START = 8;
	static constexpr int WALL3_Y_END = 13;

	static constexpr int WALL4_X = 50;
	static constexpr int WALL4_Y_START = 10;
	static constexpr int WALL4_Y_END = 13;

	static constexpr int WALL5_X = 55;
	static constexpr int WALL5_Y_START = 15;
	static constexpr int WALL5_Y_END = 16;

	static constexpr int WALL6_X = 50;
	static constexpr int WALL6_Y_START = 3;
	static constexpr int WALL6_Y_END = 8;

	static constexpr int WALL7_X = 60;
	static constexpr int WALL7_Y_START = 11;
	static constexpr int WALL7_Y_END = 11;

	//FLOORS:
	static constexpr int FLOOR1_X_START = 40;
	static constexpr int FLOOR1_X_END = 90;
	static constexpr int FLOOR1_Y = 8;

	static constexpr int FLOOR2_X_START = 40;
	static constexpr int FLOOR2_X_END = 50;
	static constexpr int FLOOR2_Y = 13;

	static constexpr int FLOOR3_X_START = 50;
	static constexpr int FLOOR3_X_END = 90;
	static constexpr int FLOOR3_Y = 10;

	static constexpr int FLOOR4_X_START = 55;
	static constexpr int FLOOR4_X_END = 83;
	static constexpr int FLOOR4_Y = 14;

	//PITS:
	static constexpr int PIT1_X_START= 77;
	static constexpr int PIT1_X_END = 79;
	static constexpr int PIT1_Y = 8;

	static constexpr int PIT2_X_START = 67;
	static constexpr int PIT2_X_END = 69;
	static constexpr int PIT2_Y = 8;

	static constexpr int PIT3_X_START = 62;
	static constexpr int PIT3_X_END = 64;
	static constexpr int PIT3_Y = 14;

	static constexpr int PIT4_X_START = 76;
	static constexpr int PIT4_X_END = 78;
	static constexpr int PIT4_Y = 14;

	//PORTALS:
	static constexpr int PORTAL1_X_START = 52;
	static constexpr int PORTAL1_X_END = 56;
	static constexpr int PORTAL1_Y = 8;

	static constexpr int PORTAL2_X_START = 44;
	static constexpr int PORTAL2_X_END = 48;
	static constexpr int PORTAL2_Y = 2;

	//EXIT:
	static constexpr int EXIT_X_START = 86;
	static constexpr int EXIT_X_END = 89;
	static constexpr int EXIT_Y = 17;

	//BLOCKS: (x,y) of the left up
	static constexpr int SMALL_BLOCK1_X = 83;
	static constexpr int SMALL_BLOCK1_Y = 6;

	static constexpr int BIG_BLOCK1_X = 75;
	static constexpr int BIG_BLOCK1_Y = 5;

	static constexpr int SMALL_BLOCK2_X = 60;
	static constexpr int SMALL_BLOCK2_Y = 12;

	static constexpr int BIG_BLOCK2_X = 75;
	static constexpr int BIG_BLOCK2_Y = 11;

	//SHIPS START POINT: (x,y) of the left up
	static constexpr int SMALL_SHIP_X = 88;
	static constexpr int SMALL_SHIP_Y = 3;

	static constexpr int BIG_SHIP_X = 80;
	static constexpr int BIG_SHIP_Y = 3;
};
#endif
