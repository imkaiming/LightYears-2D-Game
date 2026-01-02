#pragma once

#include "framework/Core.h"
#include "framework/Level.h"
#include "framework/Actor.h"
#include "weapon/Weapon.h"
#include "bullet/Bullet.h"

namespace ly
{
	//class Level;
	//class Bullet;
	//class Weapon;
	//class Actor;

	class WeaponFactory
	{
	public:
		template <typename WeaponType>
		static weak<Weapon> createWeapon(weak<Level> level, weak<Actor> owner)
		{
			static_assert(std::is_base_of_v<Weapon, WeaponType>, "WeaponType must derive from Weapon class");

			if(level.expired() || owner.expired())
				return;

			Weapon newWeapon = level.lock()->spawnActor<WeaponType>(owner);
			BulletPool newPool 
		};

	private :
	};
}