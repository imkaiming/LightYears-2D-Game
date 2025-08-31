#pragma once

#include "framework/Core.h"

namespace ly
{
	class Weapon;
	class IWeaponHandler
	{
		//virtual ~IWeaponHandler() = default;
		virtual void equipWeapon(unique<Weapon> weapon) = 0;
		virtual void fireWeapon() = 0;
		virtual Weapon* getWeapon() const = 0;
	};
}