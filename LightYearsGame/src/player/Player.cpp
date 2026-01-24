#include "framework/utility.h"
#include "player/Player.h"
#include "framework/Actor.h"
#include "framework/Level.h"
//#include "framework/Application.h"
#include "weapon/BlueLaserWeapon.h"

namespace ly
{
	Player::Player(weak<Level> level):
		Spaceship{level, AssetKey::Texture::PLAYER, 20.f}, mMoveInput{}, mWeapon{}, mWeaponOffsetPosition{0.f, 0.f}, mWeaponOffsetRotation{0.f, 1.f}
	{
		setTeamId(getPlayerTeamId());
	}

	Player::~Player()
	{
		if(mWeapon.expired()) return;
		mWeapon.lock()->toDestroy();
	}

	void Player::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		handleInput();
		updatePosition();
		//updateRotation();
		resetInputValue();
		
	}


	void Player::updatePosition()
	{
		//LOG("move weapon");
		setVelocity(mMoveInput * mSpeed);
		if(mWeapon.lock())
			mWeapon.lock()->setActorLocation(getActorLocation() + mWeaponOffsetPosition);
	}

	void Player::updateRotation()
	{
		// no rotation for the player yet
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

		if(isPressingInputKeyRotateLeft()) { /*rotate left */ }
		if(isPressingInputKeyRotateRight()) { /*rotate right */ }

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
		if(mWeapon.lock())
			mWeapon.lock()->shoot();
	}

	weak<Weapon> Player::getWeapon() const
	{
		return mWeapon;
	}

	void Player::equipWeapon(weak<Weapon> weapon)
	{
		if(weapon.expired())
			return;
		
		mWeapon = std::move(weapon);
		mWeapon.lock()->setTeamId(getTeamId());

		setWeaponOffsetPosition({0.0f, -(getSprite().getLocalBounds().size.y * 0.5f) - (mWeapon.lock()->getSprite().getLocalBounds().size.y * 0.5f)});

		// the weapon is now a child of the player it should follow the parent
	}

	void Player::initWeapon()
	{
		weak<Weapon> blueLaserWeapon = getLevel().lock()->spawnActor<BlueLaserWeapon>(std::static_pointer_cast<Actor>(getWeakFromThis().lock()));
		equipWeapon(blueLaserWeapon);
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


//actor.get()->getSprite().setColor(sf::Color::Red);
//static sf::Sprite test{*(AssetCache::getInstance().loadTexture(texturePath)).get()};
//shared<Actor> initWeapon = std::make_shared<Weapon>(this, AssetCache::getInstance().loadTexture(texturePath));
//shared<BlueLaserWeapon> initWeapon = std::make_shared<BlueLaserWeapon>(this, AssetCache::getInstance().loadTexture(texturePath));