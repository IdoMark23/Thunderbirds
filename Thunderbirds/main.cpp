#include "game.h"

int main(){

	Game game;

	while (game.gameMenu()) {
		game.startNewGame();
	}
}
