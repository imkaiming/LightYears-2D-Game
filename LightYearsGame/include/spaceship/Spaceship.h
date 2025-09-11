#pragma once
#include "framework/Actor.h"
#include "gameplay/Health.h"
#include "interface/IMovable.h"

/* Spaceship class is responsible of the moving part of the actor */
namespace ly
{
	class Spaceship: public Actor, public IMovable
	{
	public:
		Spaceship(Level* level, shared<sf::Texture> texture, float speed);
		~Spaceship() override = default;
		void tick(float deltaTime) override;
		void render(sf::RenderWindow& window) override;
		//virtual void shoot() = 0;

		// IMOVABLE
		void move() override;
		void setSpeed(const float speed) override;
		float getSpeed() const override;
		void setVelocity(const sf::Vector2f velocity) override;
		sf::Vector2f getVelocity() const override;

		//void attack();
		void beginPlay() override;
	protected:

		sf::Vector2f mVelocity;
		float mSpeed;
		Health mHealth;
	private:
	};
}