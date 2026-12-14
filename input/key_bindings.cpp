#include "key_bindings.h"

#include <fstream>
#include <sstream>

namespace {

const char *const kCommandNames[kGameCommandCount] = {
	"move_up", "move_down", "move_left", "move_right", "end_turn",
	"ability_1", "ability_2", "ability_3", "ability_4",
	"change_display_mode", "save_game", "load_game", "exit_to_menu",
};

const char kDefaultKeys[kGameCommandCount] = {
	'w', 's', 'a', 'd', 'e', '1', '2', '3', '4', 'm', 'k', 'l', 'q',
};

const char kUnassignedKey = '\0';

}  // namespace

KeyBindings::KeyBindings() {
	for (int index = 0; index < kGameCommandCount; ++index) {
		keys_[index] = kDefaultKeys[index];
	}
}

bool KeyBindings::LoadFromFile(const std::string &path, std::string &error_message) {
	std::ifstream input(path);
	if (!input) {
		error_message = "cannot open file " + path;
		return false;
	}
	KeyArray loaded_keys;
	loaded_keys.fill(kUnassignedKey);
	if (!ReadAssignments(input, loaded_keys, error_message) ||
		!CheckAssignments(loaded_keys, error_message)) {
		return false;
	}
	keys_ = loaded_keys;
	return true;
}

bool KeyBindings::FindCommand(char key, GameCommand &command) const {
	for (int index = 0; index < kGameCommandCount; ++index) {
		if (keys_[index] == key) {
			command = static_cast<GameCommand>(index);
			return true;
		}
	}
	return false;
}

std::string KeyBindings::GetHelpText() const {
	std::string help_text;
	for (int index = 0; index < kGameCommandCount; ++index) {
		if (index > 0) {
			help_text += ", ";
		}
		help_text += std::string(1, keys_[index]) + " - " + FormatDescription(kCommandNames[index]);
	}
	return help_text;
}

bool KeyBindings::ReadAssignments(std::istream &input, KeyArray &keys, std::string &error_message) const {
	std::string line;
	int line_number = 0;
	while (std::getline(input, line)) {
		++line_number;
		const std::string line_prefix = "line " + std::to_string(line_number) + ": ";
		std::istringstream line_stream(line);
		std::string command_name;
		if (!(line_stream >> command_name) || command_name[0] == '#') {
			continue;
		}
		std::string key_text;
		std::string extra_text;
		if (!(line_stream >> key_text) || key_text.size() != 1 || (line_stream >> extra_text)) {
			error_message = line_prefix + "expected '<command> <one key>'";
			return false;
		}
		const int index = FindCommandIndex(command_name);
		if (index < 0) {
			error_message = line_prefix + "unknown command '" + command_name + "'";
			return false;
		}
		if (keys[index] != kUnassignedKey) {
			error_message = line_prefix + "command '" + command_name + "' has several keys";
			return false;
		}
		keys[index] = key_text[0];
	}
	return true;
}

bool KeyBindings::CheckAssignments(const KeyArray &keys, std::string &error_message) const {
	for (int index = 0; index < kGameCommandCount; ++index) {
		if (keys[index] == kUnassignedKey) {
			error_message = std::string("command '") + kCommandNames[index] + "' has no key";
			return false;
		}
		for (int other = index + 1; other < kGameCommandCount; ++other) {
			if (keys[index] == keys[other]) {
				error_message = std::string("key '") + keys[index] + "' is assigned to several commands";
				return false;
			}
		}
	}
	return true;
}

int KeyBindings::FindCommandIndex(const std::string &command_name) const {
	for (int index = 0; index < kGameCommandCount; ++index) {
		if (command_name == kCommandNames[index]) {
			return index;
		}
	}
	return -1;
}

std::string KeyBindings::FormatDescription(const char *command_name) const {
	std::string description(command_name);
	for (char &ch : description) {
		if (ch == '_') {
			ch = ' ';
		}
	}
	return description;
}
