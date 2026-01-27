#include "enemy/Vanguard.h"
#include "factory/WeaponSpec.h"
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
		WeaponSpec spec;
		spec.type = WeaponType::BlueLaser;
		spec.blueLaser.fireRate = 0.2f;
		spec.blueLaser.damage = 20.f;
		spec.blueLaser.ammoMag = 100;
		spec.blueLaser.bulletSpeed = 1500.f;
		spec.blueLaser.poolSize = 50;

		
		Spaceship::initWeapon(spec);
	}

}