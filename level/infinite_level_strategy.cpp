#include "infinite_level_strategy.h"

#include <stdexcept>

GameMode InfiniteLevelStrategy::GetMode() const {
	return GameMode::kInfiniteMode;
}

bool InfiniteLevelStrategy::HasLevel(int level_number) const {
	return level_number > 0;
}

LevelData InfiniteLevelStrategy::CreateLevel(int level_number) const {
	if (!HasLevel(level_number)) {
		throw std::out_of_range("infinite level number must be positive");
	}
	return builder_.Create(level_number);
}
