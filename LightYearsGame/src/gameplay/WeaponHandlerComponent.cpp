#include "gameplay/WeaponHandlerComponent.h"

//#include "weapon/BlueLaserWeapon.h"
//#include "framework/Level.h"
//#include "spaceship/Spaceship.h"
#include "factory/WeaponFactory.h"
#include "weapon/Weapon.h"
#include "factory/WeaponSpec.h"

namespace ly
{
	WeaponHandlerComponent::WeaponHandlerComponent(Actor& owner): mWeapon{}, mOwner{owner}, mWeaponOffsetPosition{0.f, 0.f}, mWeaponDistanceFromCenter{0.0f}, mWeaponOffsetRotation{sf::degrees(0.f)}
	{
	}

	WeaponHandlerComponent::~WeaponHandlerComponent()
	{
		// spaceship explode
		if(shared<Weapon> w = mWeapon.lock())
			w->toDestroy();
		mWeapon.reset();
	}

	weak<Weapon> WeaponHandlerComponent::getWeapon() const
	{
		return mWeapon;
	}

	bool WeaponHandlerComponent::isActive() const
	{
		return !mWeapon.expired();
	}

	void WeaponHandlerComponent::setOffset(sf::Vector2f position, sf::Angle rotation)
	{
		// choose facing up or down
	}

	void WeaponHandlerComponent::update(sf::Vector2f location, sf::Angle rotation)
	{
		shared<Weapon> weapon = mWeapon.lock();
		if(!weapon) return;

		weapon->setActorLocation(location + mOwner.getActorForwardDirection() * mWeaponDistanceFromCenter);
		weapon->setActorRotation(rotation + mWeaponOffsetRotation);

	}

	void WeaponHandlerComponent::fireWeapon()
	{
		if(shared<Weapon> weapon = mWeapon.lock())
			weapon->shoot();
	}

	void WeaponHandlerComponent::equipWeapon(shared<Weapon> weapon)
	{
		//shared<Weapon> weaponPtr = weapon.lock();
		if(!weapon)
			return;

		// position the weapon relative to the spaceship
		float ownerSize = mOwner.getSprite().getLocalBounds().size.y * 0.5f;
		float weaponSize = weapon->getSprite().getLocalBounds().size.y * 0.5f;

		mWeaponDistanceFromCenter = ownerSize + weaponSize;

		// the weapon should have the same direction from the spaceship
		mWeaponOffsetRotation = mOwner.getForwardDirectionOffset(); // add the weapon forward direction offset if needed

		weapon->setTeamId(mOwner.getTeamId());
		mWeapon = weapon;
	}

	void WeaponHandlerComponent::initWeapon(const WeaponSpec& spec)
	{
		shared<Object> ownerObj = mOwner.getWeakFromThis().lock();                 
		shared<Actor> ownerActor = std::dynamic_pointer_cast<Actor>(ownerObj);    
		if(!ownerActor) throw std::runtime_error("Owner is empty");
		weak<Actor> wOwner = ownerActor;                            
		shared<Weapon> weapon = WeaponFactory::createWeapon(mOwner.getLevel(), wOwner, spec);

		equipWeapon(weapon);
	}


}