#pragma once

#include "spaceship/Spaceship.h"

namespace ly
{
	class Player: public Spaceship
	{
	public:
		//Player(Level* currentLevel, const std::string& rootDirectory);
		Player(Level* currentLevel, shared<sf::Texture> mTexture);

		virtual void tick(float deltaTime) override;

		//// IMOVABLE
		void move() override;
		void setSpeed(float speed) override;
		float getSpeed() const override;
		void setVelocity(const sf::Vector2f velocity) override;
		sf::Vector2f getVelocity() const override;

		//// ISHOOTABLE
		void shoot() override;
		bool canShoot() const override;
		void setFireRate(float fireRate)override;


	private:
		// HANDLE PLAYER INPUTS
		void handleInput();
		void resetInputValue();
		void clampInputOnEdge();

		// Utilities
		bool isPressingInputKeyUp();
		bool isPressingInputKeyLeft();
		bool isPressingInputKeyRight();
		bool isPressingInputKeyDown();

		sf::Vector2f mMoveInput;

	};
}