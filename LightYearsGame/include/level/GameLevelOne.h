#pragma once 

#include "framework/Level.h"

namespace ly
{
	class Application;
	class Player;
	class GameLevelOne: public Level
	{
	public:
		GameLevelOne(Application* app);
		void runLevel() ;
	private:
		weak<Player> mPlayer;
	};
}