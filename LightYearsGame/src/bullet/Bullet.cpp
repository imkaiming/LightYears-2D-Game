#include "bullet/Bullet.h"
#include "framework/Actor.h"
#include "weapon/Weapon.h"

namespace ly
{
	Bullet::Bullet(weak<Level>  level, weak<Weapon> weapon, const char* textureKey, uint8_t teamId, float speed):
		Actor{level, textureKey}, mSpeed{speed}, mIsActive{false}, mWeapon{weapon}
	//Bullet::Bullet(weak<Level>  level, const char* textureKey, uint8_t teamId, float speed):
	//	Actor{level, textureKey}, mSpeed{speed}, mIsActive{false}
	{
		setTeamId(teamId);
		setActive(false);
		setEnablePhysic(false);
	}

	void Bullet::beginPlay()
	{
		Actor::beginPlay();
	}

	void Bullet::tick(float deltaTime)
	{
		//Actor::tick(deltaTime);
		if(!mIsActive) return;
		move(deltaTime);

		if(isOutOfWindowBounds())
		{
			setActive(false);
		}
	}

	bool Bullet::isActive() const
	{
		return mIsActive;
	}

	// a bullet is default to false. its set to true right before shooting.
	// it return to false when the bullets end its life
	void Bullet::setActive(bool isActive)
	{
		if(isActive)
		{
			getSprite().setColor(sf::Color(255, 255, 255, 255));
		} else
		{
			getSprite().setColor(sf::Color(255, 255, 255, 0));
		}
		mIsActive = isActive;
	}

	void Bullet::onActorBeginOverlap(Actor* actor)
	{
		Actor::onActorBeginOverlap(actor);
		if(isOtherHostile(actor))
		{
			//std::cout << "actor texture key :" << actor->getTextureKey() << std::endl;
			//std::cout << "bullet texture key :" << getTextureKey() << std::endl;
			actor->damageTaken(getDamage());
		}

		//setActive(false);
	}

	void Bullet::onActorEndOverlap(Actor* actor)
	{
		//Actor::onActorEndOverlap(actor);
	}

	float Bullet::getDamage()
	{
		//if(mWeapon.expired())
		//	return;
		return mWeapon.lock()->getDamage();
	}


	void Bullet::move(float deltaTime)
	{
		if(!mIsActive) return;
		Actor::addActorLocationOffset(getActorForwardDirection() * mSpeed * deltaTime);
	}
}