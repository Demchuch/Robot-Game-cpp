#ifndef OOP_INPUT_KEY_BINDINGS_H_
#define OOP_INPUT_KEY_BINDINGS_H_

#include <array>
#include <istream>
#include <string>

#include "game_command.h"

class KeyBindings {
public:
	KeyBindings();

	bool LoadFromFile(const std::string &path, std::string &error_message);

	bool FindCommand(char key, GameCommand &command) const;

	std::string GetHelpText() const;

private:
	using KeyArray = std::array<char, kGameCommandCount>;

	bool ReadAssignments(std::istream &input, KeyArray &keys, std::string &error_message) const;

	bool CheckAssignments(const KeyArray &keys, std::string &error_message) const;

	int FindCommandIndex(const std::string &command_name) const;

	std::string FormatDescription(const char *command_name) const;

	KeyArray keys_;
};

#endif  // OOP_INPUT_KEY_BINDINGS_H_
