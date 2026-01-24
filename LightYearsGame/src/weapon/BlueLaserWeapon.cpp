#include "weapon/BlueLaserWeapon.h"
#include "framework/Core.h"
//#include "framework/Level.h"


#include <SFML/System/Time.hpp>

namespace ly
{

	BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner):
		Weapon{level, owner, AssetKey::Texture::GUN00, 0.2f, 20.f, 100},
		mPoolSize{50},
		mPool{nullptr}
	{
	}

	BlueLaserWeapon::BlueLaserWeapon(weak<Level> level, weak<Actor> owner, size_t poolSize):
		Weapon{level, owner, AssetKey::Texture::GUN00, 0.2f, 20.f, 100},
		mPoolSize{poolSize},
		mPool{nullptr}
	{
	}

	//BlueLaserWeapon::~BlueLaserWeapon()
	//{
	//	LOG("blue laser weapon destroyed");
	//}

	void BlueLaserWeapon::initialisation()
	{
		if(mPool) return;   // init une seule fois
		shared<Weapon> sharedWeapon = std::static_pointer_cast<Weapon>(getWeakFromThis().lock());
		if(!sharedWeapon) throw std::runtime_error("BlueLaserWeapon initialisation weak expired!");
		mPool = std::make_unique<BulletPool<BlueLaserBullet>>(getLevel(), sharedWeapon, mPoolSize);
	}

	void BlueLaserWeapon::beginPlay()
	{
		Weapon::beginPlay();
		initialisation();
	}

	void BlueLaserWeapon::tick(float deltaTime)
	{
		if(mPool)
			mPool->tick(deltaTime);
	}

	void BlueLaserWeapon::render(sf::RenderWindow& window)
	{
		if(mPool)
			mPool->render(window);
		Actor::render(window);
	}

	// ISHOOTABLE

	void BlueLaserWeapon::shoot()
	{
		if(!mPool)initialisation();
		if(!canShoot() || isActive()) return;

		mCoolDownClock.restart();
		mPool->shoot(getActorLocation(), getActorRotation());
	}

	size_t BlueLaserWeapon::getPoolSize() const
	{
		return mPoolSize;
	}

}
