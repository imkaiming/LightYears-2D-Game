#include "bullet/BlueLaserBullet.h"
//#include "framework/Actor.h"

namespace ly
{
	BlueLaserBullet::BlueLaserBullet(Level* level, shared<sf::Texture> texture):
		Bullet{level, texture, 500.f}
	{
	}
}
