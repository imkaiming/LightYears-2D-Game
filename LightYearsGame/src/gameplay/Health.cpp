#include "gameplay/Health.h"
#include "framework/Core.h"

#include <algorithm>


namespace ly
{
	Health::Health(float health, float maxHealth): mHealth{health}, mMaxHealth{maxHealth}, mAlive{true}
	{
	}
	void Health::changeHealth(float amount)
	{
		mHealth = std::clamp(mHealth + amount, 0.0f, mMaxHealth);

		if(mHealth == 0.0)
			setAlive(false);

		if(amount < 0.0)
		{
			damaging(amount);
			if(!isAlive())
			{
				LOG("dead");
			}
		} else
		{
			healing(amount);
		}

		onHealthChanged.broadcast(amount, mHealth, mMaxHealth);
	}

	void Health::healing(float amount)
	{
		LOG("heal: %f \thealth: %f", amount, mHealth);
	}

	void Health::damaging(float amount)
	{
		//LOG("damage: %f \thealth: %f", amount, mHealth);
		onDamageTaken.broadcast(amount, mHealth, mMaxHealth);

	}

	void Health::healthEmpty()
	{
		onHealthEmpty.broadcast();
	}

	void Health::setAlive(bool alive)
	{
		mAlive = alive;
	}

	bool Health::isAlive() const
	{
		return mAlive;
	}

	float Health::getHealth() const
	{
		return mHealth;
	}

	float Health::getMaxHealth() const
	{
		return mMaxHealth;
	}
}