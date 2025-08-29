#include "player/Player.h"
#include "sfml/System.hpp"

namespace ly
{
	//Player::Player(Level* currentLevel, const std::string& rootDirectory):
	//	Spaceship{currentLevel, AssetManager::getInstance().loadTexture("")}
	//{
	//}
	Player::Player(Level* currentLevel, shared<sf::Texture> mTexture):
		Spaceship{currentLevel, mTexture},
		mMoveInput{}, mSpeed{20.f}
	{
	}
	void Player::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		handleInput();
		consumeInput(deltaTime);
	}
	void Player::setSpeed(float speed)
	{
		mSpeed = speed;
	}
	float Player::getSpeed()
	{
		return mSpeed;
	}
	void Player::handleInput()
	{
		if(isMovingUp())
			mMoveInput.y = -1.f;
		if(isMovingDown())
			mMoveInput.y = 1.f;
		if(isMovingLeft())
			mMoveInput.x = -1.f;
		if(isMovingRight())
			mMoveInput.x = 1.f;
		

	}

	void Player::consumeInput(float deltaTime)
	{
		setVelocity(mMoveInput * mSpeed);
		mMoveInput.x = mMoveInput.y = 0.f;
	}
	bool Player::isMovingUp()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
			return true;
		return false;
	}
	bool Player::isMovingLeft()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
			return true;
		return false;
	}
	bool Player::isMovingRight()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
			return true;
		return false;
	}
	bool Player::isMovingDown()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
			return true;
		return false;
	}
}