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
	GameApplication::GameApplication(): Application{600, 980, "Light Years", sf::Style::Titlebar | sf::Style::Close}, 
		counter{0.f},
		currentLevel{loadLevel<Level>()}
	{
		//weak<Level> newLevel = loadLevel<Level>();
		actorToDestroy = currentLevel.lock()->SpawnActor<Actor>(GetResourceDir() + "SpaceShooterRedux/PNG/playerShip1_blue.png");
		actorToDestroy.lock()->setActorLocation(sf::Vector2f(300, 490));
		actorToDestroy.lock()->setActorRotation(sf::degrees(0.f));
	}

	GameApplication::~GameApplication()
	{
	}


	void GameApplication::tick(float deltaTime)
	{
		/*counter += deltaTime;
		if(counter > 2.f)
		{
			if(!actorToDestroy.expired())
			{
				actorToDestroy.lock()->Destroy();
			}
		}*/
		//if(counter > 3.f)
		//{
		//	currentLevel.lock()->printAll();
		//}
	}

}