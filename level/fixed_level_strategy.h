#ifndef OOP_LEVEL_FIXED_LEVEL_STRATEGY_H_
#define OOP_LEVEL_FIXED_LEVEL_STRATEGY_H_

#include <string>
#include <vector>

#include "../ability/ability_factory.h"
#include "../game/game_mode.h"
#include "level_data.h"

class FixedLevelStrategy {
public:
	explicit FixedLevelStrategy(const std::vector<std::string> &level_files);

	GameMode GetMode() const;

	bool HasLevel(int level_number) const;

	LevelData CreateLevel(int level_number) const;

private:
	Robot CreateLevelRobot(Team team, int row, int col) const;

	std::vector<std::string> level_files_;
	AbilityFactory ability_factory_;
};

#endif  // OOP_LEVEL_FIXED_LEVEL_STRATEGY_H_
