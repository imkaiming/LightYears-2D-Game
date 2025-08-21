#include "framework/GameApplication.h"
#include "framework/Level.h"

// implementation of the entry point method
ly::Application* GetApplication()
{
	return new ly::GameApplication{};
}

namespace ly
{

	GameApplication::GameApplication()
	{
		weak<Level> newLevel = loadLevel<Level>();
		newLevel.lock()->SpawnActor<Actor>();
	}

	GameApplication::~GameApplication()
	{
	}

}