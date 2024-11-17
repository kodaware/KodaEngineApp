#include <iostream>
#include "./Game/Game.h"

int main(int argc, char* argv[]) {
	Game game;			// Creates a new game object on the Stack

	game.Initialize();
	game.Run();
	game.Destroy();

    return 0;
}