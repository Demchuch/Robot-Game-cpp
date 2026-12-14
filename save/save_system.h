#ifndef OOP_SAVE_SAVE_SYSTEM_H_
#define OOP_SAVE_SAVE_SYSTEM_H_

#include <istream>
#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "../ability/ability_factory.h"
#include "../status/status_factory.h"
#include "game_save_data.h"

class SaveSystem {
public:
	bool Save(const std::string &path, const GameSaveData &data, std::string &error_message) const;

	bool Load(const std::string &path, std::unique_ptr<GameSaveData> &data,
			std::string &error_message) const;

private:
	void WriteField(std::ostream &output, const GameField &field) const;

	void WriteFactories(std::ostream &output, const std::vector<RobotFactory> &factories) const;

	void WriteRobots(std::ostream &output, const std::vector<Robot> &robots) const;

	int ReadInt(std::istream &input, const std::string &label) const;

	int ReadIntInRange(std::istream &input, int min_value, int max_value,
					const std::string &label) const;

	bool ReadBool(std::istream &input, const std::string &label) const;

	GameField ReadField(std::istream &input) const;

	std::vector<RobotFactory> ReadFactories(std::istream &input, const GameField &field) const;

	std::vector<Robot> ReadRobots(std::istream &input) const;

	Robot ReadRobot(std::istream &input) const;

	AbilityFactory ability_factory_;
	StatusFactory status_factory_;
};

#endif  // OOP_SAVE_SAVE_SYSTEM_H_
