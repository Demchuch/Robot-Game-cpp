#include "game_save_data.h"

#include <stdexcept>
#include <utility>

#include "../config/game_constants.h"

GameSaveData::GameSaveData(GameMode mode, int current_level, const GameField &field,
						const std::vector<Robot> &robots,
						const std::vector<RobotFactory> &factories)
	: mode_(mode),
	  current_level_(current_level),
	  field_(field),
	  robots_(robots),
	  factories_(factories) {
	ValidateMetadata();
	ValidateFactories();
	ValidateRobots();
}

GameMode GameSaveData::GetMode() const {
	return mode_;
}

int GameSaveData::GetCurrentLevel() const {
	return current_level_;
}

const GameField &GameSaveData::GetField() const {
	return field_;
}

const std::vector<Robot> &GameSaveData::GetRobots() const {
	return robots_;
}

const std::vector<RobotFactory> &GameSaveData::GetFactories() const {
	return factories_;
}

void GameSaveData::ValidateMetadata() const {
	if (current_level_ < 1) {
		throw std::invalid_argument("saved level number must be positive");
	}
	switch (mode_) {
		case GameMode::kFixedLevels:
			if (current_level_ > kFixedLevelCount) {
				throw std::invalid_argument("saved fixed level exceeds maximum");
			}
			break;
		case GameMode::kRandomLevels:
			if (current_level_ > kRandomLevelCount) {
				throw std::invalid_argument("saved random level exceeds maximum");
			}
			break;
		case GameMode::kInfiniteMode:
			break;
		default:
			throw std::invalid_argument("unknown game mode in save data");
	}
}

void GameSaveData::ValidateFactories() const {
	for (std::size_t i = 0; i < factories_.size(); ++i) {
		const RobotFactory &factory = factories_[i];
		for (int dr = 0; dr < kFactorySize; ++dr) {
			for (int dc = 0; dc < kFactorySize; ++dc) {
				const int row = factory.GetRow() + dr;
				const int col = factory.GetCol() + dc;
				if (!field_.IsInside(row, col)) {
					throw std::invalid_argument("factory is outside the field");
				}
				if (field_.GetCell(row, col).GetWalkable()) {
					throw std::invalid_argument("factory cells must be unwalkable");
				}
				for (std::size_t j = i + 1; j < factories_.size(); ++j) {
					if (factories_[j].Occupies(row, col)) {
						throw std::invalid_argument("factories cannot overlap");
					}
				}
			}
		}
	}
}

void GameSaveData::ValidateRobots() const {
	int player_count = 0;
	int living_enemy_count = 0;
	std::vector<std::pair<int, int>> occupied_cells;

	for (const Robot &robot : robots_) {
		if (!field_.IsInside(robot.GetRow(), robot.GetCol())) {
			throw std::invalid_argument("robot is outside the field");
		}
		if (robot.GetTeam() == Team::kPlayer) {
			++player_count;
			if (robot.GetHealth() == 0) {
				throw std::invalid_argument("saved player robot must be alive");
			}
		} else if (robot.GetTeam() == Team::kEnemy && robot.GetHealth() > 0) {
			++living_enemy_count;
		}
		if (robot.GetHealth() > 0) {
			if (!field_.GetCell(robot.GetRow(), robot.GetCol()).GetWalkable()) {
				throw std::invalid_argument("living robot cannot stand on unwalkable cell");
			}
			for (const std::pair<int, int> &cell : occupied_cells) {
				if (cell.first == robot.GetRow() && cell.second == robot.GetCol()) {
					throw std::invalid_argument("two living robots share the same cell");
				}
			}
			occupied_cells.emplace_back(robot.GetRow(), robot.GetCol());
		}
	}
	if (player_count != 1) {
		throw std::invalid_argument("save must contain exactly one player robot");
	}
	if (living_enemy_count < 1) {
		throw std::invalid_argument("save must contain at least one living enemy");
	}
}
