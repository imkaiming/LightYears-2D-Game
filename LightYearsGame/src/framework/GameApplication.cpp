#include "framework/GameApplication.h"
#include "framework/Level.h"
#include "framework/Core.h"
#include "player/Player.h"
#include "enemy/Vanguard.h"
#include "config.h"

// implementation of the entry point method
ly::Application* GetApplication()
{
	return new ly::GameApplication{};
}

namespace ly
{

	// calling the application constructor because it is not the default one
	GameApplication::GameApplication(): Application{980, 980, "Light Years", sf::Style::Titlebar | sf::Style::Close},
		counter{0.f},
		mLevel{loadLevel<Level>()}
	{

		AssetLookUp::getInstance().loadFromFile("assets.json");
		//AssetLookUp::getInstance().printAll();
		AssetCache::getInstance().setAssetRootDirectory(GetResourceDir());

		//LOG("PLAYER = %s", AssetKey::Texture::PLAYER);
		player = mLevel.lock()->spawnActor<Player>();
		player.lock()->setActorLocation(sf::Vector2f(getWindowSize().x / 2, getWindowSize().y / 2));
		//player.lock()->setActorRotation(sf::degrees(0.f));
		player.lock()->initWeapon();

		weak<Spaceship> spaceship = mLevel.lock()->spawnActor<Spaceship>(20.f);
		spaceship.lock()->setActorLocation(sf::Vector2f(400.f, 100.f));
		spaceship.lock()->setActorRotation(sf::degrees(-90.f));
		spaceship.lock()->setTeamId(spaceship.lock()->getEnemyTeamId());

		//weak<Actor> meteor1 = mLevel.lock()->spawnActor<Actor>(AssetLookUp::getInstance().getResource(AssetKey::Texture::METEORBROWNBIG1));
		//meteor1.lock()->setActorLocation(sf::Vector2f{100.f, 100.f});
		//meteor1.lock()->setEnablePhysic(true);

		//meteor2 = mLevel.lock()->spawnActor<Actor>(AssetLookUp::getInstance().getResource(AssetKey::Texture::METEORBROWNBIG1));
		//meteor2.lock()->setActorLocation(sf::Vector2f{150.f, 150.f});
		//meteor2.lock()->setEnablePhysic(true);
		
		weak<Vanguard> vanguard = mLevel.lock()->spawnActor<Vanguard>();
		vanguard.lock()->setActorLocation(sf::Vector2f(200.f, 200.f));
		//vanguard.lock()->setActorRotation(sf::degrees(0.f));
		vanguard.lock()->initWeapon();

		AssetCache::getInstance().printAll();
	}

	GameApplication::~GameApplication()
	{
	}


	void GameApplication::tick(float deltaTime)
	{
		Application::tick(deltaTime);

		//counter += deltaTime;
		//if(counter >= 3.f && meteor2.lock()) 
		//{
		//	meteor2.lock()->toDestroy();
		//	meteor2.reset(); 
		//}
	}

}