#ifndef OOP_SAVE_GAME_SAVE_DATA_H_
#define OOP_SAVE_GAME_SAVE_DATA_H_

#include <vector>

#include "../game/game_mode.h"
#include "../gamefield/gamefield.h"
#include "../robot/robot.h"
#include "../robotfactory/robotfactory.h"

class GameSaveData {
public:
	GameSaveData(GameMode mode, int current_level, const GameField &field,
				const std::vector<Robot> &robots, const std::vector<RobotFactory> &factories);

	GameMode GetMode() const;

	int GetCurrentLevel() const;

	const GameField &GetField() const;

	const std::vector<Robot> &GetRobots() const;

	const std::vector<RobotFactory> &GetFactories() const;

private:
	void ValidateMetadata() const;

	void ValidateFactories() const;

	void ValidateRobots() const;

	GameMode mode_;
	int current_level_;
	GameField field_;
	std::vector<Robot> robots_;
	std::vector<RobotFactory> factories_;
};

#endif  // OOP_SAVE_GAME_SAVE_DATA_H_
