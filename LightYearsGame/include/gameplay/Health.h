#pragma once

namespace ly
{
	class Health
	{
	public:
		Health(float health, float maxHealth);
		void changeHealth(float amount);
		float getHealth() const;
		float getMaxHealth() const;
		bool isAlive() const;
		void setAlive(bool alive);

	private:
		void healing(float amount);
		void damaging(float amount);

		bool mAlive;
		float mHealth, mMaxHealth;
	};
}