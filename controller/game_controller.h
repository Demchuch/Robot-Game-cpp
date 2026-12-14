#ifndef OOP_CONTROLLER_GAME_CONTROLLER_H_
#define OOP_CONTROLLER_GAME_CONTROLLER_H_

#include <exception>
#include <memory>
#include <string>
#include <utility>

#include "../config/game_constants.h"
#include "../gameloop/game_phase.h"
#include "../input/game_command.h"
#include "../input/input_system.h"
#include "../save/game_save_data.h"
#include "../save/save_system.h"
#include "../visualizer/display_mode.h"
#include "../visualizer/visualizer.h"

template <typename GameType>
class GameController {
public:
	GameController(GameType &game, const InputSystem &input_system,
				const Visualizer &visualizer, const SaveSystem &save_system)
		: game_(game),
		input_system_(input_system),
		visualizer_(visualizer),
		save_system_(save_system) {}

	void Run() {
		while (!game_.IsFinished() && loaded_save_ == nullptr) {
			Render();
			if (game_.GetPhase() == GamePhase::kChoosingTarget) {
				HandleTargetInput();
			} else {
				HandleCommandInput();
			}
		}
		if (loaded_save_ == nullptr) {
			Render();
		}
	}

	std::unique_ptr<GameSaveData> TakeLoadedSave() {
		return std::move(loaded_save_);
	}

private:
	void Render() const {
		visualizer_.Draw(game_.GetField(), game_.GetRobots(), game_.GetFactories(), display_mode_);
		visualizer_.DrawLevelNumber(game_.GetCurrentLevel());
		visualizer_.DrawControlsHelp(input_system_.GetControlsHelp());
		if (!status_message_.empty()) {
			visualizer_.DrawMessage(status_message_);
		}
		switch (game_.GetPhase()) {
			case GamePhase::kChoosingStartingAbility:
				visualizer_.DrawAbilityChoice("Choose your starting ability (use ability keys):",
											game_.GetAbilityOptions());
				break;
			case GamePhase::kChoosingRankUpReward:
				visualizer_.DrawAbilityChoice(
					"Rank up! Choose an ability to get or upgrade (use ability keys):",
					game_.GetAbilityOptions());
				break;
			case GamePhase::kChoosingTarget:
				visualizer_.DrawTargetPrompt();
				break;
			case GamePhase::kPlayerTurn:
			case GamePhase::kFinished:
				break;
		}
	}

	void HandleCommandInput() {
		GameCommand command;
		if (!input_system_.ReadCommand(command)) {
			command = GameCommand::kExitToMenu;
		}
		status_message_.clear();
		if (command == GameCommand::kChangeDisplayMode) {
			display_mode_ = static_cast<DisplayMode>(
				(static_cast<int>(display_mode_) + 1) % kDisplayModeCount);
			return;
		}
		if (command == GameCommand::kSaveGame) {
			HandleSave();
			return;
		}
		if (command == GameCommand::kLoadGame) {
			HandleLoad();
			return;
		}
		game_.ExecuteCommand(command);
	}

	void HandleTargetInput() {
		status_message_.clear();
		int row_offset = 0;
		int col_offset = 0;
		if (input_system_.ReadTargetOffset(row_offset, col_offset)) {
			game_.SelectTarget(row_offset, col_offset);
		} else {
			game_.CancelTargetSelection();
		}
	}

	void HandleSave() {
		if (game_.GetPhase() != GamePhase::kPlayerTurn) {
			status_message_ = "Save/load is available only during your turn.";
			return;
		}
		std::string error_message;
		try {
			GameSaveData save_data(game_.GetMode(), game_.GetCurrentLevel(),
								game_.GetField(), game_.GetRobots(), game_.GetFactories());
			if (save_system_.Save(kSaveFile, save_data, error_message)) {
				status_message_ = std::string("Game saved to ") + kSaveFile + ".";
			} else {
				status_message_ = "Save failed: " + error_message;
			}
		} catch (const std::exception &ex) {
			status_message_ = std::string("Save failed: ") + ex.what();
		}
	}

	void HandleLoad() {
		if (game_.GetPhase() != GamePhase::kPlayerTurn) {
			status_message_ = "Save/load is available only during your turn.";
			return;
		}
		std::string error_message;
		if (!save_system_.Load(kSaveFile, loaded_save_, error_message)) {
			status_message_ = "Load failed: " + error_message;
		}
	}

	GameType &game_;
	const InputSystem &input_system_;
	const Visualizer &visualizer_;
	const SaveSystem &save_system_;
	DisplayMode display_mode_ = DisplayMode::kStandard;
	std::string status_message_;
	std::unique_ptr<GameSaveData> loaded_save_;
};

#endif  // OOP_CONTROLLER_GAME_CONTROLLER_H_
