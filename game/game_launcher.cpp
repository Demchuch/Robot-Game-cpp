#include "game_launcher.h"

#include "../config/game_constants.h"
#include "../level/fixed_level_strategy.h"
#include "../level/infinite_level_strategy.h"
#include "../level/random_level_strategy.h"

void GameLauncher::LoadControls() {
	std::string error_message;
	if (!input_system_.LoadControls(kControlsFile, error_message)) {
		menu_notice_ = "Controls file is invalid (" + error_message +
					   "). Default controls are used.";
	}
}

void GameLauncher::Run() {
	LoadControls();
	int choice = -1;
	while (choice != 0) {
		visualizer_.ClearScreen();
		if (!menu_notice_.empty()) {
			visualizer_.DrawMessage(menu_notice_);
			visualizer_.DrawMessage("");
			menu_notice_.clear();
		}
		visualizer_.DrawMessage("Main menu");
		visualizer_.DrawMessage("1) New game");
		visualizer_.DrawMessage("2) Load game");
		visualizer_.DrawMessage("0) Exit");
		visualizer_.DrawPrompt("Choice: ");
		choice = input_system_.ReadMenuChoice(2);
		switch (choice) {
			case 1:
				StartNewGame();
				break;
			case 2:
				LoadGame();
				break;
			default:
				break;
		}
	}
}

void GameLauncher::StartNewGame() {
	visualizer_.ClearScreen();
	visualizer_.DrawMessage("Choose game mode");
	visualizer_.DrawMessage("1) Fixed levels");
	visualizer_.DrawMessage("2) Random levels (" + std::to_string(kRandomLevelCount) + ")");
	visualizer_.DrawMessage("3) Infinite mode");
	visualizer_.DrawMessage("0) Back");
	visualizer_.DrawPrompt("Choice: ");
	const int mode_choice = input_system_.ReadMenuChoice(3);
	switch (mode_choice) {
		case 1:
			PlayNewGame(FixedLevelStrategy({kFixedLevel1File, kFixedLevel2File}));
			break;
		case 2:
			PlayNewGame(RandomLevelStrategy<kRandomLevelCount>());
			break;
		case 3:
			PlayNewGame(InfiniteLevelStrategy());
			break;
		default:
			break;
	}
}

void GameLauncher::LoadGame() {
	std::unique_ptr<GameSaveData> save_data;
	std::string error_message;
	if (!save_system_.Load(kSaveFile, save_data, error_message)) {
		menu_notice_ = "Load failed: " + error_message;
		return;
	}
	RunLoadedChain(std::move(save_data));
}

void GameLauncher::RunLoadedChain(std::unique_ptr<GameSaveData> save_data) {
	while (save_data != nullptr) {
		GameResult result = GameResult::kReturnToMenu;
		std::unique_ptr<GameSaveData> next_save;
		switch (save_data->GetMode()) {
			case GameMode::kFixedLevels:
				next_save = PlayLoadedGame(FixedLevelStrategy({kFixedLevel1File, kFixedLevel2File}),
										*save_data, result);
				break;
			case GameMode::kRandomLevels:
				next_save = PlayLoadedGame(RandomLevelStrategy<kRandomLevelCount>(),
										*save_data, result);
				break;
			case GameMode::kInfiniteMode:
				next_save = PlayLoadedGame(InfiniteLevelStrategy(), *save_data, result);
				break;
		}
		if (next_save == nullptr) {
			ShowGameResult(result);
		}
		save_data = std::move(next_save);
	}
}

void GameLauncher::ShowGameResult(GameResult result) {
	switch (result) {
		case GameResult::kGameCompleted:
			menu_notice_ = "All levels completed. You win!";
			break;
		case GameResult::kPlayerDefeated:
			menu_notice_ = "Your robot was destroyed. Game over";
			break;
		default:
			menu_notice_ = "Returned to main menu";
			break;
	}
}

Robot GameLauncher::CreatePlayer() const {
	return Robot(100, 10, 50, 100, Team::kPlayer, kFieldHeight / 2,
				 kFieldWidth / 2, 4, kVisionRadius);
}
