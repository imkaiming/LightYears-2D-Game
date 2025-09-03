#include "framework/GameApplication.h"
#include "framework/Level.h"
#include "framework/Core.h"
#include "framework/AssetKey.h"
#include "player/Player.h"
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
		currentLevel{loadLevel<Level>()}
	{
		AssetConfig::getInstance().loadFromFile("assets.json");
		//AssetConfig::getInstance().printAll();
		AssetCache::getInstance().setAssetRootDirectory(GetResourceDir());

		player = currentLevel.lock()->spawnActor<Player>(AssetConfig::getInstance().getResource(AssetKey::Texture::PLAYER));
		player.lock()->setActorLocation(sf::Vector2f(getWindowSize().x / 2, getWindowSize().y / 2));
		player.lock()->setActorRotation(sf::degrees(0.f));
		//player.lock()->setVelocity(sf::Vector2f(0, -2.f));
	}

	GameApplication::~GameApplication()
	{
	}


	void GameApplication::tick(float deltaTime)
	{

		//if(counter > 3.f)
		//{
		//	currentLevel.lock()->printAll();
		//}
	}

}