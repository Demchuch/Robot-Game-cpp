#ifndef OOP_LEVEL_LEVEL_DATA_H_
#define OOP_LEVEL_LEVEL_DATA_H_

#include <vector>

#include "../gamefield/gamefield.h"
#include "../robot/robot.h"
#include "../robotfactory/robotfactory.h"

class LevelData {
public:
	LevelData(const GameField &field, int player_row, int player_col,
			const std::vector<Robot> &other_robots, const std::vector<RobotFactory> &factories);

	GameField &GetField();

	std::vector<RobotFactory> &GetFactories();

	std::vector<Robot> CreateRobots(const Robot &player) const;

	int GetPlayerRow() const;

	int GetPlayerCol() const;

private:
	GameField field_;
	int player_row_;
	int player_col_;
	std::vector<Robot> other_robots_;
	std::vector<RobotFactory> factories_;
};

#endif  // OOP_LEVEL_LEVEL_DATA_H_
