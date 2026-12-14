#include "fixed_level_strategy.h"

#include <fstream>
#include <stdexcept>

#include "../config/game_constants.h"

FixedLevelStrategy::FixedLevelStrategy(const std::vector<std::string> &level_files)
	: level_files_(level_files) {
	if (level_files_.empty()) {
		throw std::invalid_argument("fixed level strategy requires at least one level file");
	}
}

GameMode FixedLevelStrategy::GetMode() const {
	return GameMode::kFixedLevels;
}

bool FixedLevelStrategy::HasLevel(int level_number) const {
	return level_number > 0 && static_cast<std::size_t>(level_number) <= level_files_.size();
}

LevelData FixedLevelStrategy::CreateLevel(int level_number) const {
	if (!HasLevel(level_number)) {
		throw std::out_of_range("fixed level number is out of range");
	}
	std::ifstream input(level_files_[static_cast<std::size_t>(level_number - 1)]);
	if (!input) {
		throw std::runtime_error("cannot open level file: " + level_files_[static_cast<std::size_t>(level_number - 1)]);
	}

	int width = 0;
	int height = 0;
	if (!(input >> width >> height) || width <= kMinFieldSize || height <= kMinFieldSize ||
		width >= kMaxFieldSize || height >= kMaxFieldSize) {
		throw std::runtime_error("invalid level dimensions");
	}
	std::string line;
	std::getline(input, line);
	GameField field(width, height);
	std::vector<Robot> other_robots;
	std::vector<RobotFactory> factories;
	int player_row = -1;
	int player_col = -1;
	for (int row = 0; row < height; ++row) {
		if (!std::getline(input, line)) {
			throw std::runtime_error("level map row has an invalid width");
		}
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (static_cast<int>(line.size()) != width) {
			throw std::runtime_error("level map row has an invalid width");
		}
		for (int col = 0; col < width; ++col) {
			char symbol = line[static_cast<std::size_t>(col)];
			switch (symbol) {
				case '#':
					field.SetWalkable(row, col, false);
					break;
				case '.':
					break;
				case '~':
					field.SetMovementCost(row, col, kSlowCellThreshold);
					break;
				case 'P':
					if (player_row >= 0) {
						throw std::runtime_error("level map must contain exactly one player spawn");
					}
					player_row = row;
					player_col = col;
					break;
				case 'A':
					other_robots.push_back(CreateLevelRobot(Team::kAlly, row, col));
					break;
				case 'E':
					other_robots.push_back(CreateLevelRobot(Team::kEnemy, row, col));
					break;
				case 'F':
					for (int dr = 0; dr < kFactorySize; ++dr) {
						for (int dc = 0; dc < kFactorySize; ++dc) {
							for (const RobotFactory &existing : factories) {
								if (existing.Occupies(row + dr, col + dc)) {
									throw std::runtime_error("factories cannot overlap");
								}
							}
						}
					}
					factories.emplace_back(row, col, kFactorySpawnInterval);
					factories.back().PlaceOn(field);
					break;
				default:
					throw std::runtime_error("level map contains an unknown symbol");
			}
		}
	}
	if (player_row < 0) {
		throw std::runtime_error("level map must contain exactly one player spawn");
	}
	if (!field.GetCell(player_row, player_col).GetWalkable()) {
		throw std::runtime_error("player spawn must be on a walkable cell");
	}
	bool has_enemy = false;
	for (const Robot &robot : other_robots) {
		if (robot.GetTeam() == Team::kEnemy) {
			has_enemy = true;
		}
		if (!field.GetCell(robot.GetRow(), robot.GetCol()).GetWalkable()) {
			throw std::runtime_error("robots must be placed on walkable cells outside factories");
		}
	}
	if (!has_enemy) {
		throw std::runtime_error("level map must contain at least one enemy");
	}
	return LevelData(field, player_row, player_col, other_robots, factories);
}

Robot FixedLevelStrategy::CreateLevelRobot(Team team, int row, int col) const {
	Robot robot(kSpawnedMaxHealth, kSpawnedAttackPower, kSpawnedMaxEnergy,
				kSpawnedExperienceToNextRank, team, row, col, kSpawnedSpeed, kVisionRadius);
	if (team == Team::kEnemy) {
		robot.AddAbility(ability_factory_.CreateRandomForEnemy());
	}
	return robot;
}
