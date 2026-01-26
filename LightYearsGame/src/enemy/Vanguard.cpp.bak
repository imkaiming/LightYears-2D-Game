#include "enemy/Vanguard.h"
#include <framework/Utility.h>

namespace ly
{
	Vanguard::Vanguard(weak<Level> level): EnemySpaceship{level, AssetKey::Texture::ENEMYGREEN1, 200.f}, mBlueLaserWeapon{}
	{
		setVelocity(sf::Vector2f{0.1f, 0.1f});
		setTeamId(getEnemyTeamId());
	}

	Vanguard::~Vanguard()
	{
		if(mBlueLaserWeapon.expired()) return;
		mBlueLaserWeapon.lock()->toDestroy();
	}

	void Vanguard::beginPlay()
	{
		EnemySpaceship::beginPlay();
	}

	void Vanguard::initWeapon()
	{
		mBlueLaserWeapon = getLevel().lock()->spawnActor<BlueLaserWeapon>(std::static_pointer_cast<Actor>(getWeakFromThis().lock()), 10);
		if(mBlueLaserWeapon.lock())
		{
			mBlueLaserWeapon.lock()->setTeamId(getTeamId());
			mWeaponOffsetPosition = {0.0f,
				getSprite().getLocalBounds().size.y * 0.5f +(mBlueLaserWeapon.lock()->getSprite().getLocalBounds().size.y * 0.5f)
			};
			mWeaponOffsetRotation = rotationToVector(getActorRotation().asDegrees() - 180);
		}
	}

	void Vanguard::updatePosition()
	{
		if(mBlueLaserWeapon.expired()) return;
		mBlueLaserWeapon.lock()->setActorLocation(getActorLocation() + mWeaponOffsetPosition);

		mBlueLaserWeapon.lock()->setActorRotation(getActorRotation() + mWeaponOffsetRotation.angle());
	}

	void Vanguard::tick(float deltaTime)
	{
		EnemySpaceship::tick(deltaTime);
		updatePosition();
		fireWeapon();
	}

	void Vanguard::render(sf::RenderWindow& window)
	{
		EnemySpaceship::render(window);
	}

	void Vanguard::fireWeapon()
	{
		if(mBlueLaserWeapon.expired()) return;
		mBlueLaserWeapon.lock()->shoot();
	}


}