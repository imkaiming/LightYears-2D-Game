#pragma once

#include "framework/Actor.h"

namespace ly
{
	class Bullet: public Actor
	{
	public:
		Bullet(Level* level, shared<sf::Texture> texture, float speed);
		void beginPlay() override;

		void tick(float deltaTime) override;
		void reset();
		//void render(sf::RenderWindow& window) override;
		bool isActive() const;
		void setActive(bool isActive);
		//void setActorLocation(const sf::Vector2f& location) override;
	protected:

		void move(float deltaTime);
		float mSpeed;
		bool mIsActive;
	};
}