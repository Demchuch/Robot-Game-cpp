#include <cstdlib>
#include <ctime>

#include "game/game_launcher.h"

int main() {
	std::srand(static_cast<unsigned int>(std::time(nullptr)));
	GameLauncher launcher;
	launcher.Run();
	return 0;
}
