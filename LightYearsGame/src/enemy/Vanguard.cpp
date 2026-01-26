#include "enemy/Vanguard.h"
#include <framework/Utility.h>

namespace ly
{
	Vanguard::Vanguard(weak<Level> level): EnemySpaceship{level, AssetKey::Texture::ENEMYGREEN1, 50.f}
	{
		//setVelocity(sf::Vector2f{50.f, 50.f});
	}

	Vanguard::~Vanguard()
	{
	}

	void Vanguard::beginPlay()
	{
		EnemySpaceship::beginPlay();
	}

	void Vanguard::tick(float deltaTime)
	{
		EnemySpaceship::tick(deltaTime);
		update();
		Spaceship::fireWeapon();
	}
}