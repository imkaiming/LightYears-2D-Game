#include "bullet/Bullet.h"
#include "framework/Actor.h"

namespace ly
{
	//Bullet::Bullet(weak<Level>  level, const char* textureKey, float speed) : Actor{level, textureKey}, mSpeed{speed}, mBaseSpeed{speed}
	//{
	//	setActive(false);
	//	setEnablePhysic(false);
	//}

	Bullet::Bullet(weak<Level>  level, const char* textureKey, float speed, uint8_t teamId, float damage):
		Actor{level, textureKey}, mSpeed{speed}, mIsActive{false}, mDamage{damage}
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
			setEnablePhysic(false);
		}
	}

	void Bullet::onActorEndOverlap(Actor* actor)
	{
	}

	void Bullet::configureRuntime(const BulletRuntime& rt)
	{
		setTeamId(rt.teamId);
		mDamage = rt.damage;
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