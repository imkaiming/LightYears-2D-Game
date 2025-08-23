#include "framework/GameApplication.h"
#include "framework/Level.h"

// implementation of the entry point method
ly::Application* GetApplication()
{
	return new ly::GameApplication{};
}

namespace ly
{

	// calling the application constructor because it is not the default one
	GameApplication::GameApplication(): Application{600, 980, "Light Years", sf::Style::Titlebar | sf::Style::Close} // bitmask
		, counter{0.f}
	{
		weak<Level> newLevel = loadLevel<Level>();
		//newLevel.lock()->SpawnActor<Actor>();
		actorToDestroy = newLevel.lock()->SpawnActor<Actor>();
		actorToDestroy.lock()->setTexture("C:\\Users\\user\\source\\repos\\LightYears\\LightYearsGame\\assets\\SpaceShooterRedux\\PNG\\playerShip1_blue.png");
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