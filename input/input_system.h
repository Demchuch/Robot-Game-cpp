#ifndef OOP_INPUT_INPUT_SYSTEM_H_
#define OOP_INPUT_INPUT_SYSTEM_H_

#include <string>

#include "game_command.h"
#include "key_bindings.h"

class InputSystem {
public:
	bool LoadControls(const std::string &path, std::string &error_message);

	bool ReadCommand(GameCommand &command) const;

	bool ReadTargetOffset(int &row_offset, int &col_offset) const;

	int ReadMenuChoice(int max_choice) const;

	std::string GetControlsHelp() const;

private:
	KeyBindings bindings_;
};

#endif  // OOP_INPUT_INPUT_SYSTEM_H_
