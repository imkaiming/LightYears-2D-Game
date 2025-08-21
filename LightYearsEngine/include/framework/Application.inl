#pragma once
#include "framework/Level.h"

namespace ly
{

	template<typename LevelType>
	weak<LevelType> Application::loadLevel()
	{
		static_assert(std::is_base_of_v<Level, LevelType>,
					  "LevelType must inherit from Level");

		// create one level and assign it to the current level
		//shared<LevelType> newLevel{new LevelType{this}};

		shared<LevelType> newLevel = std::make_shared<LevelType>(this);
		currentLevel = newLevel; // the application is the owner of the level

		return newLevel; // return a weak pointer which act like an observer
	}
}