#include "save_system.h"

#include <array>
#include <exception>
#include <fstream>
#include <stdexcept>

#include "../config/game_constants.h"

namespace {

const char *const kSaveHeader = "ROBOT_GAME_SAVE_V1";

}

bool SaveSystem::Save(const std::string &path, const GameSaveData &data,
					std::string &error_message) const {
	std::ofstream output(path);
	if (!output) {
		error_message = "cannot open save file for writing: " + path;
		return false;
	}
	output << kSaveHeader << '\n';
	output << static_cast<int>(data.GetMode()) << ' '
		   << data.GetCurrentLevel() << '\n';
	WriteField(output, data.GetField());
	WriteFactories(output, data.GetFactories());
	WriteRobots(output, data.GetRobots());
	if (!output) {
		error_message = "failed to write save file: " + path;
		return false;
	}
	return true;
}

bool SaveSystem::Load(const std::string &path, std::unique_ptr<GameSaveData> &data,
					std::string &error_message) const {
	std::ifstream input(path);
	if (!input) {
		error_message = "cannot open save file: " + path;
		return false;
	}
	std::string header;
	if (!(input >> header) || header != kSaveHeader) {
		error_message = "invalid save file header";
		return false;
	}
	try {
		const GameMode mode = static_cast<GameMode>(ReadIntInRange(input, 0, 2, "game mode"));
		const int current_level = ReadInt(input, "current level");
		const GameField field = ReadField(input);
		const std::vector<RobotFactory> factories = ReadFactories(input, field);
		const std::vector<Robot> robots = ReadRobots(input);

		std::string extra_token;
		if (input >> extra_token) {
			throw std::invalid_argument("unexpected trailing data in save file");
		}
		std::unique_ptr<GameSaveData> loaded = std::make_unique<GameSaveData>(
			mode, current_level, field, robots, factories);
		data = std::move(loaded);
		return true;
	} catch (const std::exception &ex) {
		error_message = ex.what();
		return false;
	}
}

void SaveSystem::WriteField(std::ostream &output, const GameField &field) const {
	output << field.GetWidth() << ' ' << field.GetHeight() << '\n';
	for (int row = 0; row < field.GetHeight(); ++row) {
		for (int col = 0; col < field.GetWidth(); ++col) {
			const Cell &cell = field.GetCell(row, col);
			output << (cell.GetWalkable() ? 1 : 0) << ' '
				   << cell.GetMovementCost() << ' '
				   << (cell.GetKnown() ? 1 : 0) << ' '
				   << cell.GetStatuses().size();
			for (StatusType status_type : cell.GetStatuses()) {
				output << ' ' << static_cast<int>(status_type);
			}
			output << '\n';
		}
	}
}

void SaveSystem::WriteFactories(std::ostream &output,
								const std::vector<RobotFactory> &factories) const {
	output << factories.size() << '\n';
	for (const RobotFactory &factory : factories) {
		output << factory.GetRow() << ' '
			   << factory.GetCol() << ' '
			   << factory.GetTurnsBetweenSpawns() << ' '
			   << factory.GetTurnsSinceSpawn() << '\n';
	}
}

void SaveSystem::WriteRobots(std::ostream &output, const std::vector<Robot> &robots) const {
	output << robots.size() << '\n';
	for (const Robot &robot : robots) {
		output << static_cast<int>(robot.GetTeam()) << ' '
			   << robot.GetRow() << ' '
			   << robot.GetCol() << ' '
			   << robot.GetHealth() << ' '
			   << robot.GetMaxHealth() << ' '
			   << robot.GetAttackPower() << ' '
			   << robot.GetEnergy() << ' '
			   << robot.GetMaxEnergy() << ' '
			   << robot.GetExperience() << ' '
			   << robot.GetExperienceToNextRank() << ' '
			   << robot.GetRank() << ' '
			   << robot.GetSpeed() << ' '
			   << robot.GetRemainingSpeed() << ' '
			   << robot.GetVisionRadius() << ' '
			   << robot.GetPendingRankUps() << '\n';

		output << robot.GetAbilities().size();
		for (const std::shared_ptr<Ability> &ability : robot.GetAbilities()) {
			output << ' ' << static_cast<int>(ability->GetType())
				   << ' ' << ability->GetUpgradeCount();
		}
		output << '\n';

		output << robot.GetStatuses().size();
		for (const std::shared_ptr<Status> &status : robot.GetStatuses()) {
			output << ' ' << static_cast<int>(status->GetType())
				   << ' ' << status->GetValue();
		}
		output << '\n';
	}
}

int SaveSystem::ReadInt(std::istream &input, const std::string &label) const {
	int value = 0;
	if (!(input >> value)) {
		throw std::invalid_argument("invalid or missing " + label);
	}
	return value;
}

int SaveSystem::ReadIntInRange(std::istream &input, int min_value, int max_value,
							const std::string &label) const {
	const int value = ReadInt(input, label);
	if (value < min_value || value > max_value) {
		throw std::invalid_argument(label + " is out of range");
	}
	return value;
}

bool SaveSystem::ReadBool(std::istream &input, const std::string &label) const {
	return ReadIntInRange(input, 0, 1, label) == 1;
}

GameField SaveSystem::ReadField(std::istream &input) const {
	const int width = ReadIntInRange(input, kMinFieldSize + 1, kMaxFieldSize - 1, "field width");
	const int height = ReadIntInRange(input, kMinFieldSize + 1, kMaxFieldSize - 1, "field height");
	GameField field(width, height);
	for (int row = 0; row < height; ++row) {
		for (int col = 0; col < width; ++col) {
			const bool walkable = ReadBool(input, "cell walkable");
			const int movement_cost = ReadInt(input, "cell movement_cost");
			const bool known = ReadBool(input, "cell known");
			const int status_count = ReadIntInRange(input, 0, kMaxCellStatuses, "cell status count");
			if (!walkable && status_count > 0) {
				throw std::invalid_argument("unwalkable cell cannot have statuses");
			}

			field.SetWalkable(row, col, walkable);
			field.SetMovementCost(row, col, movement_cost);
			field.SetCellKnown(row, col, known);
			for (int i = 0; i < status_count; ++i) {
				const StatusType status_type = static_cast<StatusType>(
					ReadIntInRange(input, 0, kStatusTypeCount - 1, "cell status type"));
				field.AddCellStatus(row, col, status_type);
			}
		}
	}
	return field;
}

std::vector<RobotFactory> SaveSystem::ReadFactories(std::istream &input,
													const GameField &field) const {
	const int max_factories = field.GetWidth() * field.GetHeight();
	const int count = ReadIntInRange(input, 0, max_factories, "factory count");
	std::vector<RobotFactory> factories;
	for (int i = 0; i < count; ++i) {
		const int row = ReadInt(input, "factory row");
		const int col = ReadInt(input, "factory col");
		const int turns_between_spawns = ReadInt(input, "factory turns_between_spawns");
		const int turns_since_spawn = ReadInt(input, "factory turns_since_spawn");
		RobotFactory factory(row, col, turns_between_spawns);
		factory.SetTurnsSinceSpawn(turns_since_spawn);
		factories.push_back(factory);
	}
	return factories;
}

std::vector<Robot> SaveSystem::ReadRobots(std::istream &input) const {
	const int count = ReadIntInRange(input, 2, kMaxFieldSize * kMaxFieldSize, "robot count");
	std::vector<Robot> robots;
	for (int i = 0; i < count; ++i) {
		robots.push_back(ReadRobot(input));
	}
	return robots;
}

Robot SaveSystem::ReadRobot(std::istream &input) const {
	const Team team = static_cast<Team>(ReadIntInRange(input, 0, 2, "robot team"));
	const int row = ReadInt(input, "robot row");
	const int col = ReadInt(input, "robot col");
	const int health = ReadInt(input, "robot health");
	const int max_health = ReadInt(input, "robot max_health");
	const int attack_power = ReadInt(input, "robot attack_power");
	const int energy = ReadInt(input, "robot energy");
	const int max_energy = ReadInt(input, "robot max_energy");
	const int experience = ReadInt(input, "robot experience");
	const int experience_to_next_rank = ReadInt(input, "robot experience_to_next_rank");
	const int rank = ReadInt(input, "robot rank");
	const int speed = ReadInt(input, "robot speed");
	const int remaining_speed = ReadInt(input, "robot remaining_speed");
	const int vision_radius = ReadInt(input, "robot vision_radius");
	const int pending_rank_ups = ReadInt(input, "robot pending_rank_ups");

	Robot robot(max_health, attack_power, max_energy, experience_to_next_rank,
				team, row, col, speed, vision_radius);
	robot.RestoreState(health, energy, experience, rank, remaining_speed, pending_rank_ups);

	const int ability_count = ReadIntInRange(input, 0, kAbilityTypeCount, "robot ability count");
	for (int i = 0; i < ability_count; ++i) {
		const AbilityType ability_type = static_cast<AbilityType>(
			ReadIntInRange(input, 0, kAbilityTypeCount - 1, "ability type"));
		const int upgrade_count = ReadIntInRange(input, 0, kMaxAbilityUpgrades, "ability upgrades");
		std::shared_ptr<Ability> ability = ability_factory_.Create(ability_type);
		for (int u = 0; u < upgrade_count; ++u) {
			ability->Upgrade();
		}
		if (!robot.AddAbility(ability)) {
			throw std::invalid_argument("duplicate ability in save file");
		}
	}

	const int status_count = ReadIntInRange(input, 0, kStatusTypeCount, "robot status count");
	std::array<bool, kStatusTypeCount> seen_statuses{};
	for (int i = 0; i < status_count; ++i) {
		const int status_type_int = ReadIntInRange(input, 0, kStatusTypeCount - 1, "status type");
		const int status_value = ReadInt(input, "status value");
		if (seen_statuses[static_cast<std::size_t>(status_type_int)]) {
			throw std::invalid_argument("duplicate status in save file");
		}
		seen_statuses[static_cast<std::size_t>(status_type_int)] = true;
		robot.AddStatus(status_factory_.Create(static_cast<StatusType>(status_type_int), status_value));
	}
	return robot;
}
