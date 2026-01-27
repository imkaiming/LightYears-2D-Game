#pragma once

#include "framework/Core.h"

namespace ly
{
	class Weapon;
	class Level;
	class Actor;
	struct WeaponSpec;
	class WeaponFactory
	{
	public:

		static shared<Weapon> createWeapon(weak<Level> level, weak<Actor> owner, const WeaponSpec& spec);

	};
}