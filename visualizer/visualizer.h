//
// Created by Maksim on 30.09.2026.
//

#ifndef OOP_VISUALIZER_H
#define OOP_VISUALIZER_H

#include <memory>
#include <string>
#include <vector>

#include "../ability/ability.h"
#include "../gamefield/gamefield.h"
#include "../robot/robot.h"
#include "../robot/team.h"
#include "../robotfactory/robotfactory.h"
#include "display_mode.h"

class Visualizer {
public:
	void Draw(const GameField &field, const std::vector<Robot> &robots,
			const std::vector<RobotFactory> &factories, DisplayMode mode) const;

	void DrawLevelNumber(int level_number) const;

	void DrawControlsHelp(const std::string &help_text) const;

	void DrawAbilityChoice(const std::string &title,
						const std::vector<std::shared_ptr<Ability>> &options) const;

	void DrawTargetPrompt() const;

	void DrawMessage(const std::string &message) const;

	void DrawPrompt(const std::string &prompt) const;

	void ClearScreen() const;

private:
	std::string DescribeAbility(const Ability &ability) const;

	std::string GetCellSymbol(const GameField &field, const std::vector<Robot> &robots,
							const std::vector<RobotFactory> &factories, int row, int col,
							DisplayMode mode) const;

	const Robot *FindVisibleRobotAt(const std::vector<Robot> &robots, int row, int col) const;

	std::string GetModeDescription(DisplayMode mode) const;

	void DrawHud(const GameField &field, const std::vector<Robot> &robots, DisplayMode mode) const;

	void DrawPlayer(const Robot &player) const;

	void DrawRobotRow(const Robot &robot, const Robot &player) const;

	std::string GetStatusNames(const Robot &robot) const;

	std::string GetAbilityNames(const Robot &robot) const;

	const char *GetRobotSymbol(Team team) const;

	bool IsFactoryAt(const std::vector<RobotFactory> &factories, int row, int col) const;
};

#endif //OOP_VISUALIZER_H
