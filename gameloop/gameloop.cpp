//
// Created by Maksim on 30.09.2026.
//

#include "gameloop.h"

#include <stdexcept>

#include "../config/game_constants.h"

GameLoop::GameLoop(GameField &game_field, std::vector<Robot> &robots,
				std::vector<RobotFactory> &factories,
				bool resume_in_progress)
	: game_field_(game_field),
	factories_(factories),
	robots_(robots),
	movement_system_(game_field_),
	enemy_controller_(robots_, movement_system_, game_field_) {
	for (const RobotFactory &factory : factories_) {
		factory.PlaceOn(game_field_);
	}
	if (resume_in_progress) {
		RevealAroundPlayer();
		Robot &player = FindPlayerRobot();
		if (player.GetAbilities().empty()) {
			phase_ = GamePhase::kChoosingStartingAbility;
		} else if (player.ConsumeRankUp()) {
			phase_ = GamePhase::kChoosingRankUpReward;
		}
	} else {
		if (FindPlayerRobot().GetAbilities().empty()) {
			RevealAroundPlayer();
			phase_ = GamePhase::kChoosingStartingAbility;
		} else {
			StartTurn();
		}
	}
}

void GameLoop::ExecuteCommand(GameCommand command) {
	if (phase_ == GamePhase::kFinished) {
		return;
	}
	if (command == GameCommand::kExitToMenu) {
		Finish(GameResult::kReturnToMenu);
		return;
	}
	switch (phase_) {
		case GamePhase::kChoosingStartingAbility:
			ChooseStartingAbility(command);
			break;
		case GamePhase::kPlayerTurn:
			ExecutePlayerCommand(command);
			break;
		case GamePhase::kChoosingRankUpReward:
			ChooseRankUpReward(command);
			break;
		case GamePhase::kChoosingTarget:
		case GamePhase::kFinished:
			break;
	}
}

void GameLoop::SelectTarget(int row_offset, int col_offset) {
	if (phase_ != GamePhase::kChoosingTarget) {
		return;
	}
	Robot &player = FindPlayerRobot();
	player.UseAbility(pending_ability_index_, player.GetRow() + row_offset,
					player.GetCol() + col_offset, game_field_, robots_);
	FinishPlayerAction();
}

void GameLoop::CancelTargetSelection() {
	if (phase_ == GamePhase::kChoosingTarget) {
		phase_ = GamePhase::kPlayerTurn;
	}
}

GamePhase GameLoop::GetPhase() const {
	return phase_;
}

GameResult GameLoop::GetResult() const {
	return result_;
}

const GameField &GameLoop::GetField() const {
	return game_field_;
}

const std::vector<Robot> &GameLoop::GetRobots() const {
	return robots_;
}

const std::vector<RobotFactory> &GameLoop::GetFactories() const {
	return factories_;
}

std::vector<std::shared_ptr<Ability>> GameLoop::GetAbilityOptions() const {
	std::vector<std::shared_ptr<Ability>> options;
	for (int i = 0; i < kAbilityTypeCount; ++i) {
		options.push_back(ability_factory_.Create(static_cast<AbilityType>(i)));
	}
	return options;
}

void GameLoop::ExecutePlayerCommand(GameCommand command) {
	switch (command) {
		case GameCommand::kMoveUp:
			MovePlayer(-1, 0);
			break;
		case GameCommand::kMoveDown:
			MovePlayer(1, 0);
			break;
		case GameCommand::kMoveLeft:
			MovePlayer(0, -1);
			break;
		case GameCommand::kMoveRight:
			MovePlayer(0, 1);
			break;
		case GameCommand::kEndTurn:
			EndPlayerTurn();
			break;
		case GameCommand::kAbility1:
		case GameCommand::kAbility2:
		case GameCommand::kAbility3:
		case GameCommand::kAbility4:
			StartAbility(static_cast<std::size_t>(GetAbilitySlot(command)));
			break;
		default:
			break;
	}
}

void GameLoop::ChooseStartingAbility(GameCommand command) {
	const int slot = GetAbilitySlot(command);
	if (slot < 0 || slot >= kAbilityTypeCount) {
		return;
	}
	FindPlayerRobot().AddAbility(ability_factory_.Create(static_cast<AbilityType>(slot)));
	StartTurn();
	phase_ = GamePhase::kPlayerTurn;
}

void GameLoop::ChooseRankUpReward(GameCommand command) {
	const int slot = GetAbilitySlot(command);
	if (slot < 0 || slot >= kAbilityTypeCount) {
		return;
	}
	std::shared_ptr<Ability> chosen = ability_factory_.Create(static_cast<AbilityType>(slot));
	FindPlayerRobot().AddOrUpgradeAbility(chosen);
	FinishPlayerAction();
}

void GameLoop::MovePlayer(int row_offset, int col_offset) {
	Robot &player = FindPlayerRobot();
	TryMoveRobot(player, player.GetRow() + row_offset, player.GetCol() + col_offset);
	FinishPlayerAction();
}

void GameLoop::StartAbility(std::size_t ability_index) {
	Robot &player = FindPlayerRobot();
	if (ability_index >= player.GetAbilities().size()) {
		return;
	}
	if (player.GetAbilities()[ability_index]->NeedsTarget()) {
		pending_ability_index_ = ability_index;
		phase_ = GamePhase::kChoosingTarget;
		return;
	}
	player.UseAbility(ability_index, player.GetRow(), player.GetCol(), game_field_, robots_);
	FinishPlayerAction();
}

void GameLoop::EndPlayerTurn() {
	enemy_controller_.AiTurn();
	SpawnEnemies();
	EndTurnAll();
	RevealAroundPlayer();
	if (!FinishLevelIfOver()) {
		StartTurn();
	}
}

void GameLoop::FinishPlayerAction() {
	RevealAroundPlayer();
	if (IsPlayerDefeated()) {
		Finish(GameResult::kPlayerDefeated);
		return;
	}
	Robot &player = FindPlayerRobot();
	if (player.ConsumeRankUp()) {
		phase_ = GamePhase::kChoosingRankUpReward;
		return;
	}
	if (!FinishLevelIfOver()) {
		phase_ = GamePhase::kPlayerTurn;
	}
}

bool GameLoop::FinishLevelIfOver() {
	if (IsPlayerDefeated()) {
		Finish(GameResult::kPlayerDefeated);
		return true;
	}
	if (AllEnemiesDefeated()) {
		Finish(GameResult::kLevelCompleted);
		return true;
	}
	return false;
}

void GameLoop::Finish(GameResult result) {
	phase_ = GamePhase::kFinished;
	result_ = result;
}

int GameLoop::GetAbilitySlot(GameCommand command) const {
	if (command < GameCommand::kAbility1 || command > GameCommand::kAbility4) {
		return -1;
	}
	return static_cast<int>(command) - static_cast<int>(GameCommand::kAbility1);
}

bool GameLoop::AllEnemiesDefeated() const {
	for (const Robot &robot : robots_) {
		if (robot.GetTeam() == Team::kEnemy && robot.GetHealth() > 0) {
			return false;
		}
	}
	return true;
}

Robot &GameLoop::FindPlayerRobot() const {
	for (Robot &robot : robots_) {
		if (robot.GetTeam() == Team::kPlayer) {
			return robot;
		}
	}
	throw std::runtime_error("no player robot");
}

bool GameLoop::IsPlayerDefeated() const {
	return FindPlayerRobot().GetHealth() == 0;
}

void GameLoop::StartTurn() {
	ResetSpeed();
	RegenerateEnergy();
	RevealAroundPlayer();
}

void GameLoop::RegenerateEnergy() {
	for (Robot &robot : robots_) {
		robot.RegenerateEnergy(kRegenerateEnergy);
	}
}

void GameLoop::ResetSpeed() {
	for (Robot &robot : robots_) {
		robot.ResetSpeed();
	}
}

bool GameLoop::TryMoveRobot(Robot &robot, int target_row, int target_col) const {
	Robot *opponent = enemy_controller_.FindRobotAt(target_row, target_col);
	return movement_system_.Action(robot, opponent, target_row, target_col);
}

void GameLoop::RevealAroundPlayer() {
	game_field_.ClearVisibility();
	Robot &player = FindPlayerRobot();
	int radius = player.GetVisionRadius();
	int row = player.GetRow();
	int col = player.GetCol();

	for (int dr = -radius; dr <= radius; ++dr) {
		for (int dc = -radius; dc <= radius; ++dc) {
			if ((dr * dr + dc * dc) <= radius * radius) {
				if (game_field_.IsInside(row + dr, col + dc)) {
					game_field_.RevealCell(row + dr, col + dc);
				}
			}
		}
	}
}

bool GameLoop::IsCellFree(int row, int col) const {
	return (game_field_.IsInside(row, col) && game_field_.GetCell(row, col).GetWalkable() &&
			enemy_controller_.FindRobotAt(row, col) == nullptr);
}

void GameLoop::SpawnEnemies() {
	for (RobotFactory &factory : factories_) {
		factory.EndTurn();
		if (!factory.IsReadyToSpawn()) {
			continue;
		}
		for (const std::pair<int, int> &cell : factory.GetAdjacentCells()) {
			if (IsCellFree(cell.first, cell.second)) {
				robots_.push_back(factory.CreateEnemy(cell.first, cell.second));
				break;
			}
		}
	}
}

void GameLoop::EndTurnAll() {
	for (Robot &robot : robots_) {
		if (robot.GetHealth() > 0) {
			robot.EndTurn();
		}
	}
}
