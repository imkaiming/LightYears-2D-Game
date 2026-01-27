#include "framework/utility.h"
#include "player/Player.h"
#include "framework/Actor.h"
#include "framework/Level.h"
#include "factory/WeaponSpec.h"
//#include "framework/Application.h"
//#include "weapon/BlueLaserWeapon.h"

namespace ly
{
	Player::Player(weak<Level> level):
		Spaceship{level, AssetKey::Texture::PLAYER, 750.f}, mMoveInput{}
	{
		setTeamId(getPlayerTeamId());
		setForwardDirectionOffset(sf::degrees(0.0f));
	}

	void Player::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		handleInput();
		update();
		resetInputValue();

	}


	void Player::update()
	{
		setVelocity(mMoveInput * mSpeed);
		Spaceship::update();
	}

	void Player::initWeapon()
	{
		WeaponSpec spec;
		spec.blueLaser.fireRate = 0.2f;
		spec.blueLaser.damage = 20.f;
		spec.blueLaser.ammoMag = 100;
		spec.blueLaser.bulletSpeed = 1500.f;
		spec.blueLaser.poolSize = 50;

		Spaceship::initWeapon(spec);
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

		if(isPressingInputKeyRotateLeft()) { /* rotate left */ }

		if(isPressingInputKeyRotateRight()) { /* rotate right */ }

		if(isPressingInputKeyFire())
			Spaceship::fireWeapon();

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

	bool Player::isPressingInputKeyRotateRight()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
			return true;
		return false;
	}

	bool Player::isPressingInputKeyRotateLeft()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
			return true;
		return false;
	}

	bool Player::isPressingInputKeyFire()
	{
		if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E) || sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
			return true;
		return false;

	}

}