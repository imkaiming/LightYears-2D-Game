#include "bullet/Bullet.h"
#include "framework/Actor.h"
#include "weapon/Weapon.h"

namespace ly
{
	Bullet::Bullet(weak<Level>  level, const char* textureKey, uint8_t teamId, float speed, float damage):
		Actor{level, textureKey}, mSpeed{speed}, mIsActive{false}, mDamage{damage}
	//Bullet::Bullet(weak<Level>  level, weak<Weapon> weapon, const char* textureKey, uint8_t teamId, float speed):
	//	Actor{level, textureKey}, mSpeed{speed}, mIsActive{false}, mWeapon{weapon}
	{
		setTeamId(teamId);
		setActive(false);
		setEnablePhysic(false);
	}

	void Bullet::tick(float deltaTime)
	{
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
	// it return to false when the bullets end its life cycle
	void Bullet::setActive(bool isActive)
	{
		if(isActive)
		{
			//LOG("bullet team id : %d", getTeamId());
			getSprite().setColor(sf::Color(255, 255, 255, 255));
		} else
		{
			getSprite().setColor(sf::Color(255, 255, 255, 0));
		}
		mIsActive = isActive;
	}

	void Bullet::onActorBeginOverlap(Actor* actor)
	{
		if(isOtherHostile(actor))
		{
			actor->damageTaken(getDamage());
			setActive(false);
		}
	}

	void Bullet::onActorEndOverlap(Actor* actor)
	{
	}

	float Bullet::getDamage() const
	{
		return mDamage;
	}


	void Bullet::move(float deltaTime)
	{
		if(!mIsActive) return;
		Actor::addActorLocationOffset(getActorForwardDirection() * mSpeed * deltaTime);
	}
}