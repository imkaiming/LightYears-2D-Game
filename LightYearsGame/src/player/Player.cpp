#include "player/Player.h"
#include "framework/utility.h"
#include "sfml/System.hpp"

namespace ly
{
	//Player::Player(Level* currentLevel, const std::string& rootDirectory):
	//	Spaceship{currentLevel, AssetManager::getInstance().loadTexture("")}
	//{
	//}
	Player::Player(Level* currentLevel, shared<sf::Texture> mTexture):
		Spaceship{currentLevel, mTexture},
		mMoveInput{}
	{
	}
	void Player::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		handleInput();
		move();
		resetInputValue();

	}

	// IMOVABLE //

	void Player::move()
	{
		setVelocity(mMoveInput * mSpeed);
	}

	void Player::setSpeed(float speed)
	{
		mSpeed = speed;
	}

	float Player::getSpeed() const
	{
		return mSpeed;
	}

	void Player::setVelocity(const sf::Vector2f velocity)
	{
		mVelocity = velocity;
	}

	sf::Vector2f Player::getVelocity() const
	{
		return mVelocity;
	}


	// HANDLE PLAYER INPUTS //

	void Player::handleInput()
	{
		sf::Vector2f input;
		if(isPressingInputKeyUp())
			input.y = -1.f;
		if(isPressingInputKeyDown())
			input.y = 1.f;
		if(isPressingInputKeyLeft())
			input.x = -1.f;
		if(isPressingInputKeyRight())
			input.x = 1.f;

		mMoveInput.x = input.x;
		mMoveInput.y = input.y;

		clampInputOnEdge();
		normalizeVector(mMoveInput);
	}

	void Player::resetInputValue()
	{
		mMoveInput.x = mMoveInput.y = 0.f;
	}

	void Player::clampInputOnEdge()
	{
		sf::Vector2f location = getActorLocation();

		if(location.x < 0.f && isPressingInputKeyLeft())
			mMoveInput.x = 0.f;
		if(location.x > getWindowSize().x && isPressingInputKeyRight())
			mMoveInput.x = 0.f;
		if(location.y < 0 && isPressingInputKeyUp())
			mMoveInput.y = 0.f;
		if(location.y > getWindowSize().y && isPressingInputKeyDown())
			mMoveInput.y = 0.f;
	}

	// IShootable

	void Player::shoot() {}

	bool Player::canShoot() const {
		return mCanShoot;
	}

	void Player::setFireRate(float fireRate)
	{
		mFireRate = fireRate;
	}

	// Utility

	bool Player::isPressingInputKeyUp()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up))
			return true;
		return false;
	}

	bool Player::isPressingInputKeyLeft()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
			return true;
		return false;
	}

	bool Player::isPressingInputKeyRight()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
			return true;
		return false;
	}

	bool Player::isPressingInputKeyDown()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down))
			return true;
		return false;
	}
}