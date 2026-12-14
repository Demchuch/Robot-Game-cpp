#ifndef OOP_GAME_GAME_LAUNCHER_H_
#define OOP_GAME_GAME_LAUNCHER_H_

#include <memory>
#include <string>
#include <utility>

#include "../controller/game_controller.h"
#include "../input/input_system.h"
#include "../save/game_save_data.h"
#include "../save/save_system.h"
#include "../visualizer/visualizer.h"
#include "game.h"
#include "game_result.h"

class GameLauncher {
public:
	void Run();

private:
	void LoadControls();

	void StartNewGame();

	void LoadGame();

	void RunLoadedChain(std::unique_ptr<GameSaveData> save_data);

	template <typename LevelStrategyType>
	void PlayNewGame(const LevelStrategyType &strategy) {
		Game<LevelStrategyType> game(strategy, CreatePlayer());
		GameController<Game<LevelStrategyType>> controller(
			game, input_system_, visualizer_, save_system_);
		controller.Run();
		std::unique_ptr<GameSaveData> loaded_save = controller.TakeLoadedSave();
		if (loaded_save != nullptr) {
			RunLoadedChain(std::move(loaded_save));
			return;
		}
		ShowGameResult(game.GetResult());
	}

	template <typename LevelStrategyType>
	std::unique_ptr<GameSaveData> PlayLoadedGame(const LevelStrategyType &strategy,
												const GameSaveData &save_data,
												GameResult &result) const {
		Game<LevelStrategyType> game(strategy, save_data.GetCurrentLevel(),
									save_data.GetField(), save_data.GetRobots(),
									save_data.GetFactories());
		GameController<Game<LevelStrategyType>> controller(
			game, input_system_, visualizer_, save_system_);
		controller.Run();
		result = game.GetResult();
		return controller.TakeLoadedSave();
	}

	void ShowGameResult(GameResult result);

	Robot CreatePlayer() const;

	InputSystem input_system_;
	SaveSystem save_system_;
	Visualizer visualizer_;
	std::string menu_notice_;
};

#endif  // OOP_GAME_GAME_LAUNCHER_H_
