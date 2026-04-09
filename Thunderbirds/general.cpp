#include <windows.h> // for gotoxy
#include <process.h> // for system
#include <iostream>
#include "general.h"
#include "gameConfig.h"
using namespace std;

void gotoxy(int x, int y)
{
	HANDLE hConsoleOutput;
	COORD dwCursorPosition;
	cout.flush();
	dwCursorPosition.X = x;
	dwCursorPosition.Y = y;
	hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hConsoleOutput, dwCursorPosition);
	hideCursor();
}

bool isValidKey(char key) {
	if (key == (char)GameConfig::eKeys::LEFT ||
		key == (char)GameConfig::eKeys::RIGHT ||
		key == (char)GameConfig::eKeys::UP ||
		key == (char)GameConfig::eKeys::DOWN ||
		key == (char)GameConfig::eKeys::BIGSHIP ||
		key == (char)GameConfig::eKeys::SMALLSHIP ||
		key == (char)GameConfig::eKeys::ESC) {
		return true;
	}
	return false;
}

void hideCursor()
{
	HANDLE myconsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO CURSOR;
	CURSOR.dwSize = 1;
	CURSOR.bVisible = FALSE;
	SetConsoleCursorInfo(myconsole, &CURSOR);//second argument need pointer
}

void clrscr()
{
	system("cls");
}