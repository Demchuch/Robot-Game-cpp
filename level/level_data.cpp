#include "level_data.h"

LevelData::LevelData(const GameField &field, int player_row, int player_col,
					const std::vector<Robot> &other_robots, const std::vector<RobotFactory> &factories)
	: field_(field), player_row_(player_row), player_col_(player_col),
	  other_robots_(other_robots), factories_(factories) {}

GameField &LevelData::GetField() {
	return field_;
}

std::vector<RobotFactory> &LevelData::GetFactories() {
	return factories_;
}

std::vector<Robot> LevelData::CreateRobots(const Robot &player) const {
	std::vector<Robot> robots = other_robots_;
	Robot level_player = player;
	level_player.PrepareForNextLevel(player_row_, player_col_);
	robots.push_back(level_player);
	return robots;
}

int LevelData::GetPlayerRow() const {
	return player_row_;
}

int LevelData::GetPlayerCol() const {
	return player_col_;
}
