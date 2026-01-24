#pragma once

#include "enemy/EnemySpaceship.h"
#include "weapon/BlueLaserWeapon.h"
#include "framework/Level.h"

namespace ly
{
	class Vanguard: public EnemySpaceship
	{
	public:
		Vanguard(weak<Level> level);
		~Vanguard() override;

		void beginPlay() override;
		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;

		void updatePosition();
		void initWeapon();
		void fireWeapon() override;
	private:
		weak<BlueLaserWeapon> mBlueLaserWeapon;
		sf::Vector2f mWeaponOffsetPosition, mWeaponOffsetRotation;
	};
}