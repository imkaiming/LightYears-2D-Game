#include "bullet/BlueLaserBullet.h"
//#include "framework/Actor.h"

namespace ly
{
	BlueLaserBullet::BlueLaserBullet(weak<Level>  level, weak<Weapon> weapon, shared<sf::Texture> texture, uint8_t teamId):
		Bullet{level, weapon, texture, teamId, 500.f}
	{
	}
}
