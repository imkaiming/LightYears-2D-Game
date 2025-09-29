#include "framework/utility.h"
#include "player/Player.h"
#include "framework/Actor.h"
#include "framework/Level.h"
#include "framework/AssetKey.h"
#include "framework/Application.h"
#include "weapon/BlueLaserWeapon.h"

namespace ly
{
	Player::Player(weak<Level> level, shared<sf::Texture> mTexture):
		Spaceship{level, mTexture, 20.f}, mRelativeWeaponPostion{sf::Vector2f{0.f, -40.f}},
		mMoveInput{}, mWeapon{}//mWeapon{initWeapon()}
	{
		setTeamId(1);
	}

	void Player::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		handleInput();
		move();
		resetInputValue();
		//mWeapon.get()->update(deltaTime, getLevel()->getApplication()->getWindow());
		//LOG("%d", mWeapon->isCoolingDown());
	}

	void Player::render(sf::RenderWindow& window)
	{
		Actor::render(window);
	}

	void Player::move()
	{
		setVelocity(mMoveInput * mSpeed);
		//mWeapon.lock()->addActorLocationOffset(mMoveInput * mSpeed);
		if(mWeapon.lock())
			mWeapon.lock()->setActorLocation(getActorLocation() + mRelativeWeaponPostion);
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
		if(mWeapon.lock())
			mWeapon.lock()->shoot();
	}

	weak<Weapon> Player::getWeapon() const
	{
		return mWeapon;
	}

	void Player::equipWeapon(weak<Weapon> weapon)
	{
		mWeapon.reset();
		mWeapon = std::move(weapon);
		// the weapon is now a child of the player it should follow the parent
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

	void Player::initWeapon()
	{
		const std::string texturePath = AssetConfig::getInstance().getResource(AssetKey::Texture::GUN00);
		weak<Weapon> initWeapon = getLevel().lock()->spawnActor<BlueLaserWeapon>(
			texturePath, 
			std::static_pointer_cast<Actor>(getWeakFromThis().lock()));
		initWeapon.lock()->setActorLocation({getActorLocation().x + 25, getActorLocation().y + 25});
		equipWeapon(initWeapon);
	}
}


//actor.get()->getSprite().setColor(sf::Color::Red);
//static sf::Sprite test{*(AssetCache::getInstance().loadTexture(texturePath)).get()};
//shared<Actor> initWeapon = std::make_shared<Weapon>(this, AssetCache::getInstance().loadTexture(texturePath));
//shared<BlueLaserWeapon> initWeapon = std::make_shared<BlueLaserWeapon>(this, AssetCache::getInstance().loadTexture(texturePath));