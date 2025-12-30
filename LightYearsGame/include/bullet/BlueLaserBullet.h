#pragma once

#include "bullet/Bullet.h"

namespace ly
{
	class BlueLaserBullet: public Bullet
	{
	public:
		BlueLaserBullet(weak<Level>  level, weak<Weapon> weapon, shared<sf::Texture> texture, uint8_t teamId);

		void onActorBeginOverlap(Actor* actor) override;
		void onActorEndOverlap(Actor* actor) override;
	private:

	};
}