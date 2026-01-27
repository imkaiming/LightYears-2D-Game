#include "factory/WeaponFactory.h"

#include "framework/Level.h"
#include "weapon/Weapon.h"
#include "weapon/BlueLaserWeapon.h"
#include "factory/WeaponSpec.h"


namespace ly
{

	shared<Weapon> WeaponFactory::createWeapon(weak<Level> level, weak<Actor> owner, const WeaponSpec& spec)
	{
		shared<Level> lvl = level.lock();
		if(!lvl) throw std::runtime_error("no valid level to spawn in the factory weapon");

		switch(spec.type)
		{
			case WeaponType::BlueLaser:
			{
				weak<BlueLaserWeapon> weapon = lvl->spawnActor<BlueLaserWeapon>(owner, spec.blueLaser);
				if(auto w = weapon.lock())
					return w; 
				throw std::runtime_error("failed to create BlueLaser weapon");
			}

			default:
				throw std::runtime_error("unsupported weapon type in the weapon factory");

		}
	}
}