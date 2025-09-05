#pragma once

#include "bullet/Bullet.h"

namespace ly
{
	class BlueLaserBullet: public Bullet
	{
	public : 
		BlueLaserBullet(Level* level, shared<sf::Texture> texture);
	private :
	};
}