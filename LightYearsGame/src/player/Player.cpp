#include "framework/utility.h"
#include "player/Player.h"
#include "framework/Level.h"
#include "framework/Application.h"
#include "weapon/BlueLaserWeapon.h"

namespace ly
{
	Player::Player(Level* level, shared<sf::Texture> mTexture):
		Spaceship{level, mTexture},
		mMoveInput{}, mWeapon{new BlueLaserWeapon{level, this}}
	{
	}

	void Player::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		handleInput();
		move();
		resetInputValue();
		mWeapon.get()->update(deltaTime, getLevel()->getApplication()->getWindow());
		//LOG("%d", mWeapon->isCoolingDown());
	}

	void Player::move()
	{
		setVelocity(mMoveInput * mSpeed);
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
		if(isPressingInputKeyFire())
			fireWeapon();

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

	// IWEAPONHANDLER //

	void Player::fireWeapon()
	{
		if(mWeapon)
			mWeapon->shoot();
	}

	Weapon* Player::getWeapon() const
	{
		return mWeapon.get();
	}

	void Player::equipWeapon(unique<Weapon> weapon)
	{
		mWeapon = std::move(weapon);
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

	bool Player::isPressingInputKeyFire()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
			return true;
		return false;

	}
}