#pragma once

//#include "weapon/Weapon.h"

namespace ly
{
	class Weapon;
	class Bullet
	{
	public:
		Bullet(Weapon* weapon);
		void onHit();
	private:
		Weapon* mWeapon;
	};
}