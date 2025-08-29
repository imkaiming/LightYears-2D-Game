#pragma once
#include "framework/Actor.h"
#include "framework/Core.h"

namespace ly
{
	class Spaceship : public Actor
	{
	public:
		Spaceship(Level* mMasterLevel, shared<sf::Texture> texture);
		virtual void tick(float deltaTime) override;
		void setVelocity(const sf::Vector2f velocity);
		sf::Vector2f getVelocity() const;

	private:
		sf::Vector2f mVelocity;

	};
}