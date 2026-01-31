#include "enemy/Vanguard.h"
#include "factory/WeaponConfig.h"
#include "gameplay/WeaponHandlerComponent.h"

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

	void Vanguard::initWeapon()
	{
		WeaponConfig config;
		config.type = WeaponType::BlueLaser;
		config.blueLaser.fireRate = 1.0f;
		config.blueLaser.damage = 10.f;
		config.blueLaser.ammoMag = 100;
		config.blueLaser.bulletConfig.speed = 750.f;
		config.blueLaser.poolSize = 10;

		
		Spaceship::initWeapon(config);
	}

}