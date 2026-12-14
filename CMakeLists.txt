cmake_minimum_required(VERSION 3.20)
project(OOP)

set(CMAKE_CXX_STANDARD 20)
configure_file(levels/level1.txt ${CMAKE_BINARY_DIR}/levels/level1.txt COPYONLY)
configure_file(levels/level2.txt ${CMAKE_BINARY_DIR}/levels/level2.txt COPYONLY)
configure_file(config/controls.txt ${CMAKE_BINARY_DIR}/controls.txt COPYONLY)

add_executable(OOP main.cpp
		game/game.h
		game/game_mode.h
		game/game_result.h
		game/game_launcher.cpp
		game/game_launcher.h
		controller/game_controller.h
		level/level_data.cpp
		level/level_data.h
		level/fixed_level_strategy.cpp
		level/fixed_level_strategy.h
		level/random_level_builder.cpp
		level/random_level_builder.h
		level/random_level_strategy.h
		level/infinite_level_strategy.cpp
		level/infinite_level_strategy.h
		input/game_command.h
		input/key_bindings.cpp
		input/key_bindings.h
		input/input_system.cpp
		input/input_system.h
		save/game_save_data.cpp
		save/game_save_data.h
		save/save_system.cpp
		save/save_system.h
		config/game_constants.h
		robot/robot.cpp
		robot/robot.h
		robot/team.h
		cell/cell.cpp
		cell/cell.h
		gamefield/gamefield.cpp
		gamefield/gamefield.h
		movement/movement.cpp
		movement/movement.h
		gameloop/game_phase.h
		gameloop/gameloop.cpp
		gameloop/gameloop.h
		visualizer/display_mode.h
		visualizer/visualizer.cpp
		visualizer/visualizer.h
		robotfactory/robotfactory.cpp
		robotfactory/robotfactory.h
		enemycontroller/enemycontroller.cpp
		enemycontroller/enemycontroller.h
		ability/ability.h
		ability/heal_ability.cpp
		ability/heal_ability.h
		ability/area_strike_ability.h
		ability/area_strike_ability.cpp
		ability/ranged_strike_ability.cpp
		ability/teleport_ability.cpp
		ability/ranged_strike_ability.h
		ability/teleport_ability.h
		status/status.h
		status/status_base.cpp
		status/status_base.h
		status/slow_status.cpp
		status/slow_status.h
		status/overload_status.cpp
		status/overload_status.h
		status/burn_status.cpp
		status/burn_status.h
		status/shield_status.cpp
		status/shield_status.h
		status/status_type.h
		status/status_factory.cpp
		status/status_factory.h
		ability/ability_type.h
		ability/ability_factory.cpp
		ability/ability_factory.h
)
