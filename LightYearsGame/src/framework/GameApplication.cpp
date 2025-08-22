#include "framework/GameApplication.h"
#include "framework/Level.h"

// implementation of the entry point method
ly::Application* GetApplication()
{
	return new ly::GameApplication{};
}

namespace ly
{

	GameApplication::GameApplication(): counter{0.f}
	{
		weak<Level> newLevel = loadLevel<Level>();
		newLevel.lock()->SpawnActor<Actor>();
		actorToDestroy = newLevel.lock()->SpawnActor<Actor>();
	}

	GameApplication::~GameApplication()
	{
	}

	void GameApplication::tick(float deltaTime)
	{
		counter += deltaTime;
		if(counter > 2.f)
		{
			if(!actorToDestroy.expired())
			{
				actorToDestroy.lock()->Destroy();
			}
		}
	}

}