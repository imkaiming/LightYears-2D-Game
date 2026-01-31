#include "level/GameLevelOne.h"

#include "framework/Level.h"
#include "framework/TimerManager.h"
#include "framework/Core.h"
#include "player/Player.h"
#include "enemy/Vanguard.h"

namespace ly
{
	GameLevelOne::GameLevelOne(Application* app): Level{app}
	{

	}

	void GameLevelOne::runLevel()
	{
		mPlayer = spawnActor<Player>();
		mPlayer.lock()->setActorLocation(sf::Vector2f(getWindowSize().x / 2, getWindowSize().y / 2));
		mPlayer.lock()->initWeapon();

		weak<Spaceship> spaceship = spawnActor<Spaceship>(20.f);
		spaceship.lock()->setActorLocation(sf::Vector2f(400.f, 100.f));
		spaceship.lock()->setActorRotation(sf::degrees(-90.f));
		spaceship.lock()->setTeamId(spaceship.lock()->getEnemyTeamId());

		//TimerManager::get().setTimer
		//weak<Actor> meteor1 = mLevel.lock()->spawnActor<Actor>(AssetLookUp::getInstance().getResource(AssetKey::Texture::METEORBROWNBIG1));
		//meteor1.lock()->setActorLocation(sf::Vector2f{100.f, 100.f});
		//meteor1.lock()->setEnablePhysic(true);

		//meteor2 = mLevel.lock()->spawnActor<Actor>(AssetLookUp::getInstance().getResource(AssetKey::Texture::METEORBROWNBIG1));
		//meteor2.lock()->setActorLocation(sf::Vector2f{150.f, 150.f});
		//meteor2.lock()->setEnablePhysic(true);

		weak<Vanguard> vanguard = spawnActor<Vanguard>();
		vanguard.lock()->setActorLocation(sf::Vector2f(200.f, 200.f));
		vanguard.lock()->initWeapon();

	}
}
