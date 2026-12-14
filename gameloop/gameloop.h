//
// Created by Maksim on 30.09.2026.
//

#ifndef OOP_GAMELOOP_H
#define OOP_GAMELOOP_H
#include <cstddef>
#include <memory>
#include <vector>

#include "../ability/ability.h"
#include "../ability/ability_factory.h"
#include "../enemycontroller/enemycontroller.h"
#include "../game/game_result.h"
#include "../gamefield/gamefield.h"
#include "../input/game_command.h"
#include "../movement/movement.h"
#include "../robot/robot.h"
#include "../robotfactory/robotfactory.h"
#include "game_phase.h"

class GameLoop {
public:
	GameLoop(GameField &game_field, std::vector<Robot> &robots,
			std::vector<RobotFactory> &factories,
			bool resume_in_progress = false);

	void ExecuteCommand(GameCommand command);

	void SelectTarget(int row_offset, int col_offset);

	void CancelTargetSelection();

	GamePhase GetPhase() const;

	GameResult GetResult() const;

	const GameField &GetField() const;

	const std::vector<Robot> &GetRobots() const;

	const std::vector<RobotFactory> &GetFactories() const;

	std::vector<std::shared_ptr<Ability>> GetAbilityOptions() const;

private:
	GameField &game_field_;
	std::vector<RobotFactory> &factories_;
	std::vector<Robot> &robots_;
	MovementSystem movement_system_;
	EnemyController enemy_controller_;
	AbilityFactory ability_factory_;
	GamePhase phase_ = GamePhase::kPlayerTurn;
	GameResult result_ = GameResult::kLevelCompleted;
	std::size_t pending_ability_index_ = 0;

	void ExecutePlayerCommand(GameCommand command);

	void ChooseStartingAbility(GameCommand command);

	void ChooseRankUpReward(GameCommand command);

	void MovePlayer(int row_offset, int col_offset);

	void StartAbility(std::size_t ability_index);

	void EndPlayerTurn();

	void FinishPlayerAction();

	bool FinishLevelIfOver();

	void Finish(GameResult result);

	int GetAbilitySlot(GameCommand command) const;

	bool AllEnemiesDefeated() const;

	Robot &FindPlayerRobot() const;

	bool IsPlayerDefeated() const;

	void StartTurn();

	void RegenerateEnergy();

	void ResetSpeed();

	bool TryMoveRobot(Robot &robot, int target_row, int target_col) const;

	void RevealAroundPlayer();

	bool IsCellFree(int row, int col) const;

	void SpawnEnemies();

	void EndTurnAll();
};


#endif //OOP_GAMELOOP_H
