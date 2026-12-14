#ifndef OOP_INPUT_GAME_COMMAND_H_
#define OOP_INPUT_GAME_COMMAND_H_


enum class GameCommand {
	kMoveUp,
	kMoveDown,
	kMoveLeft,
	kMoveRight,
	kEndTurn,
	kAbility1,
	kAbility2,
	kAbility3,
	kAbility4,
	kChangeDisplayMode,
	kSaveGame,
	kLoadGame,
	kExitToMenu,
};

const int kGameCommandCount = 13;

#endif  // OOP_INPUT_GAME_COMMAND_H_
