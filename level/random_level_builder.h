#ifndef OOP_LEVEL_RANDOM_LEVEL_BUILDER_H_
#define OOP_LEVEL_RANDOM_LEVEL_BUILDER_H_

#include <utility>
#include <vector>

#include "level_data.h"

class RandomLevelBuilder {
public:
	LevelData Create(int level_number) const;

private:
	std::vector<std::pair<int, int>> CollectReachableCells(const GameField &field,
														   int start_row, int start_col) const;
};

#endif  // OOP_LEVEL_RANDOM_LEVEL_BUILDER_H_
