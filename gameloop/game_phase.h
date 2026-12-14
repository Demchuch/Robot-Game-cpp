#ifndef OOP_GAMELOOP_GAME_PHASE_H_
#define OOP_GAMELOOP_GAME_PHASE_H_

// Что сейчас ожидает уровень от игрока.
enum class GamePhase {
	kChoosingStartingAbility,
	kPlayerTurn,
	kChoosingTarget,
	kChoosingRankUpReward,
	kFinished,
};

#endif  // OOP_GAMELOOP_GAME_PHASE_H_
