#include "random_level_builder.h"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

#include "../ability/ability_factory.h"
#include "../config/game_constants.h"

LevelData RandomLevelBuilder::Create(int level_number) const {
	if (level_number < 1) {
		throw std::invalid_argument("level number must be positive");
	}
	GameField field(kFieldWidth, kFieldHeight);
	const int player_row = kFieldHeight / 2;
	const int player_col = kFieldWidth / 2;
	const int factory_row = 1;
	const int factory_col = kFieldWidth - kFactorySize - 1;
	for (int row = 1; row < kFieldHeight - 1; ++row) {
		for (int col = 1; col < kFieldWidth - 1; ++col) {
			if (row == player_row && col == player_col) {
				continue;
			}
			if (std::rand() % 100 < 6) {
				field.SetWalkable(row, col, false);
			} else if (std::rand() % 100 < 8) {
				field.SetMovementCost(row, col, kSlowCellThreshold);
			}
		}
	}
	if (!field.GetCell(player_row - 1, player_col).GetWalkable() &&
		!field.GetCell(player_row + 1, player_col).GetWalkable() &&
		!field.GetCell(player_row, player_col - 1).GetWalkable() &&
		!field.GetCell(player_row, player_col + 1).GetWalkable()) {
		field.SetWalkable(player_row, player_col + 1, true);
	}
	const bool has_factory = field.GetCell(factory_row, factory_col).GetWalkable();
	if (has_factory) {
		field.SetWalkableArea(factory_row, factory_col, kFactorySize, kFactorySize, false);
	}
	const int status_chance = std::min(kPercentTotal, 10 + (level_number - 1) * 5);
	field.GenerateStatuses(status_chance);

	std::vector<std::pair<int, int>> reachable_cells =
		CollectReachableCells(field, player_row, player_col);
	for (int i = static_cast<int>(reachable_cells.size()) - 1; i > 0; --i) {
		const int j = std::rand() % (i + 1);
		std::swap(reachable_cells[static_cast<std::size_t>(i)],
				  reachable_cells[static_cast<std::size_t>(j)]);
	}

	std::vector<Robot> other_robots;
	const int enemy_count = std::min(8, 2 + level_number);
	const int spawn_count = std::min(enemy_count, static_cast<int>(reachable_cells.size()));
	AbilityFactory ability_factory;
	for (int enemy_index = 0; enemy_index < spawn_count; ++enemy_index) {
		const int row = reachable_cells[static_cast<std::size_t>(enemy_index)].first;
		const int col = reachable_cells[static_cast<std::size_t>(enemy_index)].second;
		Robot enemy(kSpawnedMaxHealth, kSpawnedAttackPower,
					kSpawnedMaxEnergy, kSpawnedExperienceToNextRank,
					Team::kEnemy, row, col, kSpawnedSpeed, kVisionRadius);
		for (int rank = 1; rank < level_number; ++rank) {
			if (enemy.GetExperienceToNextRank() >= std::numeric_limits<int>::max()) {
				break;
			}
			enemy.GainExperience(enemy.GetExperienceToNextRank() - enemy.GetExperience());
		}
		while (enemy.ConsumeRankUp()) {
		}
		enemy.AddAbility(ability_factory.CreateRandomForEnemy());
		other_robots.push_back(enemy);
	}
	for (int ally_index = 0;
		 ally_index < kRandomAllyCount &&
		 spawn_count + ally_index < static_cast<int>(reachable_cells.size());
		 ++ally_index) {
		const std::size_t cell_index = static_cast<std::size_t>(spawn_count + ally_index);
		const int row = reachable_cells[cell_index].first;
		const int col = reachable_cells[cell_index].second;
		other_robots.emplace_back(kSpawnedMaxHealth, kSpawnedAttackPower,
								  kSpawnedMaxEnergy, kSpawnedExperienceToNextRank,
								  Team::kAlly, row, col, kSpawnedSpeed, kVisionRadius);
	}

	std::vector<RobotFactory> factories;
	if (has_factory) {
		factories.emplace_back(factory_row, factory_col, kFactorySpawnInterval);
		factories.back().PlaceOn(field);
	}
	return LevelData(field, player_row, player_col, other_robots, factories);
}

std::vector<std::pair<int, int>> RandomLevelBuilder::CollectReachableCells(
	const GameField &field, int start_row, int start_col) const {
	std::vector<std::vector<bool>> visited(
		static_cast<std::size_t>(field.GetHeight()),
		std::vector<bool>(static_cast<std::size_t>(field.GetWidth()), false));
	std::queue<std::pair<int, int>> pending;
	visited[static_cast<std::size_t>(start_row)][static_cast<std::size_t>(start_col)] = true;
	pending.emplace(start_row, start_col);

	std::vector<std::pair<int, int>> reachable;
	const int row_dirs[4] = {-1, 1, 0, 0};
	const int col_dirs[4] = {0, 0, -1, 1};
	while (!pending.empty()) {
		const std::pair<int, int> current = pending.front();
		pending.pop();
		for (int dir = 0; dir < 4; ++dir) {
			const int next_row = current.first + row_dirs[dir];
			const int next_col = current.second + col_dirs[dir];
			if (!field.IsInside(next_row, next_col) ||
				visited[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] ||
				!field.GetCell(next_row, next_col).GetWalkable()) {
				continue;
			}
			visited[static_cast<std::size_t>(next_row)][static_cast<std::size_t>(next_col)] = true;
			pending.emplace(next_row, next_col);
			reachable.emplace_back(next_row, next_col);
		}
	}
	return reachable;
}
