#pragma once
#include "framework/Actor.h"
//#include "framework/Core.h"
#include "interface/IMovable.h"

/* Spaceship class is responsible of the moving part of the actor */
namespace ly
{
	class Spaceship: public Actor, public IMovable
	{
	public:
		Spaceship(Level* mMasterLevel, shared<sf::Texture> texture);
		void tick(float deltaTime) override;
		//virtual void shoot() = 0;

		// IMOVABLE
		void move() override;
		void setSpeed(const float speed) override;
		float getSpeed() const override;
		void setVelocity(const sf::Vector2f velocity) override;
		sf::Vector2f getVelocity() const override;

		//void attack();

	protected:

		sf::Vector2f mVelocity;
		float mSpeed;

	private:
	};
}