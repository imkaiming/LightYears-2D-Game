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

		void setSpeed(float speed);
		float getSpeed();

	private:
		//shared<sf::Texture> mTexture;
		void handleInput();
		void consumeInput(float deltaTime);
		void clampInputOnEdge();

		bool isMovingUp();
		bool isMovingLeft();
		bool isMovingRight();
		bool isMovingDown();

		sf::Vector2f mMoveInput;
		float mSpeed;
	};
}