#ifndef OOP_GAME_GAME_H_
#define OOP_GAME_GAME_H_

#include <memory>
#include <stdexcept>
#include <vector>

#include "../gameloop/game_phase.h"
#include "../gameloop/gameloop.h"
#include "../input/game_command.h"
#include "../level/level_data.h"
#include "game_mode.h"
#include "game_result.h"

template <typename LevelStrategyType>
class Game {
public:
	Game(const LevelStrategyType &strategy, const Robot &player)
		: strategy_(strategy), player_(player) {
		StartLevel();
	}

	Game(const LevelStrategyType &strategy, int current_level, const GameField &field,
		const std::vector<Robot> &robots, const std::vector<RobotFactory> &factories)
		: strategy_(strategy),
		player_(FindPlayer(robots)),
		current_level_(current_level),
		field_(std::make_unique<GameField>(field)),
		robots_(robots),
		factories_(factories) {
		if (!strategy_.HasLevel(current_level_)) {
			throw std::invalid_argument("saved level is invalid for selected strategy");
		}
		loop_ = std::make_unique<GameLoop>(*field_, robots_, factories_, true);
	}

	void ExecuteCommand(GameCommand command) {
		loop_->ExecuteCommand(command);
		UpdateAfterCommand();
	}

	void SelectTarget(int row_offset, int col_offset) {
		loop_->SelectTarget(row_offset, col_offset);
		UpdateAfterCommand();
	}

	void CancelTargetSelection() {
		loop_->CancelTargetSelection();
	}

	bool IsFinished() const {
		return is_finished_;
	}

	GameResult GetResult() const {
		return result_;
	}

	GameMode GetMode() const {
		return strategy_.GetMode();
	}

	int GetCurrentLevel() const {
		return current_level_;
	}

	GamePhase GetPhase() const {
		return loop_->GetPhase();
	}

	const GameField &GetField() const {
		return loop_->GetField();
	}

	const std::vector<Robot> &GetRobots() const {
		return loop_->GetRobots();
	}

	const std::vector<RobotFactory> &GetFactories() const {
		return loop_->GetFactories();
	}

	std::vector<std::shared_ptr<Ability>> GetAbilityOptions() const {
		return loop_->GetAbilityOptions();
	}

private:
	void StartLevel() {
		loop_.reset();
		LevelData level = strategy_.CreateLevel(current_level_);
		field_ = std::make_unique<GameField>(level.GetField());
		robots_ = level.CreateRobots(player_);
		factories_ = level.GetFactories();
		loop_ = std::make_unique<GameLoop>(*field_, robots_, factories_);
	}

	void UpdateAfterCommand() {
		if (loop_->GetPhase() != GamePhase::kFinished) {
			return;
		}
		player_ = FindPlayer(robots_);
		const GameResult level_result = loop_->GetResult();
		if (level_result != GameResult::kLevelCompleted) {
			FinishGame(level_result);
			return;
		}
		++current_level_;
		if (!strategy_.HasLevel(current_level_)) {
			FinishGame(GameResult::kGameCompleted);
			return;
		}
		StartLevel();
	}

	void FinishGame(GameResult result) {
		is_finished_ = true;
		result_ = result;
	}

	const Robot &FindPlayer(const std::vector<Robot> &robots) const {
		for (const Robot &robot : robots) {
			if (robot.GetTeam() == Team::kPlayer) {
				return robot;
			}
		}
		throw std::runtime_error("level does not contain a player robot");
	}

	LevelStrategyType strategy_;
	Robot player_;
	int current_level_ = 1;
	std::unique_ptr<GameField> field_;
	std::vector<Robot> robots_;
	std::vector<RobotFactory> factories_;
	std::unique_ptr<GameLoop> loop_;
	bool is_finished_ = false;
	GameResult result_ = GameResult::kLevelCompleted;
};

#endif  // OOP_GAME_GAME_H_
