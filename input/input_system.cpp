#include "input_system.h"

#include <iostream>
#include <limits>

bool InputSystem::LoadControls(const std::string &path, std::string &error_message) {
	return bindings_.LoadFromFile(path, error_message);
}

bool InputSystem::ReadCommand(GameCommand &command) const {
	char key;
	while (std::cin >> key) {
		if (bindings_.FindCommand(key, command)) {
			return true;
		}
	}
	return false;
}

bool InputSystem::ReadTargetOffset(int &row_offset, int &col_offset) const {
	if (std::cin >> row_offset >> col_offset) {
		return true;
	}
	if (!std::cin.eof()) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
	}
	return false;
}

int InputSystem::ReadMenuChoice(int max_choice) const {
	int choice = -1;
	while (!(std::cin >> choice) || choice < 0 || choice > max_choice) {
		if (!std::cin) {
			if (std::cin.eof()) {
				return 0;
			}
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		}
	}
	return choice;
}

std::string InputSystem::GetControlsHelp() const {
	return bindings_.GetHelpText();
}
