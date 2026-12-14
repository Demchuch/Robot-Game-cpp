#ifndef OOP_LEVEL_RANDOM_LEVEL_STRATEGY_H_
#define OOP_LEVEL_RANDOM_LEVEL_STRATEGY_H_

#include <stdexcept>

#include "../game/game_mode.h"
#include "level_data.h"
#include "random_level_builder.h"

template <int LevelCount>
class RandomLevelStrategy {
public:
	static_assert(LevelCount > 0, "random level count must be positive");

	GameMode GetMode() const {
		return GameMode::kRandomLevels;
	}

	bool HasLevel(int level_number) const {
		return level_number > 0 && level_number <= LevelCount;
	}

	LevelData CreateLevel(int level_number) const {
		if (!HasLevel(level_number)) {
			throw std::out_of_range("random level number is out of range");
		}
		return builder_.Create(level_number);
	}

private:
	RandomLevelBuilder builder_;
};

#endif  // OOP_LEVEL_RANDOM_LEVEL_STRATEGY_H_
