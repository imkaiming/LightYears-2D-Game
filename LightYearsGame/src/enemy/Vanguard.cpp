#include "enemy/Vanguard.h"
#include <framework/Utility.h>

namespace ly
{
	Vanguard::Vanguard(weak<Level> level): EnemySpaceship{level, AssetKey::Texture::ENEMYGREEN1, 200.f}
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

	//void Vanguard::initWeapon()
	//{
	//	mWeapon= getLevel().lock()->spawnActor<BlueLaserWeapon>(std::static_pointer_cast<Actor>(getWeakFromThis().lock()), 10);
	//	if(mWeapon.lock())
	//	{
	//		mWeapon.lock()->setTeamId(getTeamId());
	//		mWeaponOffsetPosition = {0.0f,
	//			getSprite().getLocalBounds().size.y * 0.5f +(mWeapon.lock()->getSprite().getLocalBounds().size.y * 0.5f)
	//		};
	//		mWeaponOffsetRotation = rotationToVector(getActorRotation().asDegrees() - 180);
	//	}
	//}

	void Vanguard::tick(float deltaTime)
	{
		EnemySpaceship::tick(deltaTime);
		update();
		Spaceship::fireWeapon();
	}

	//void Vanguard::render(sf::RenderWindow& window)
	//{
	//	EnemySpaceship::render(window);
	//}

	//void Vanguard::fireWeapon()
	//{
		//if(mBlueLaserWeapon.expired()) return;
		//mBlueLaserWeapon.lock()->shoot();
	//}


}