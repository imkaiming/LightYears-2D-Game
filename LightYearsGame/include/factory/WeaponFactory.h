#pragma once

#include "framework/Core.h"

namespace ly
{
	class Weapon;
	class Level;
	class Actor;
	struct WeaponConfig;
	class WeaponFactory
	{
	public:

		static shared<Weapon> createWeapon(weak<Level> level, weak<Actor> owner, const WeaponConfig& config);

	};
}