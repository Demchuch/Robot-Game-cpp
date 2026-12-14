#ifndef OOP_LEVEL_INFINITE_LEVEL_STRATEGY_H_
#define OOP_LEVEL_INFINITE_LEVEL_STRATEGY_H_

#include "../game/game_mode.h"
#include "level_data.h"
#include "random_level_builder.h"

class InfiniteLevelStrategy {
public:
	GameMode GetMode() const;

	bool HasLevel(int level_number) const;

	LevelData CreateLevel(int level_number) const;

private:
	RandomLevelBuilder builder_;
};

#endif  // OOP_LEVEL_INFINITE_LEVEL_STRATEGY_H_
