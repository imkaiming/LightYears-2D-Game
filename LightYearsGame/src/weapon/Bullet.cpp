#include "weapon/Bullet.h"


namespace ly
{
	Bullet::Bullet(Weapon* weapon):
		mWeapon{weapon}
	{

	}
	void Bullet::onHit()
	{
		//mWeapon->getDamage();
	}
}