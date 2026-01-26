#include "gameplay/WeaponHandlerComponent.h"
#include "weapon/BlueLaserWeapon.h"
#include "spaceship/Spaceship.h"
#include "framework/Level.h"


namespace ly
{
		WeaponHandlerComponent::WeaponHandlerComponent(Spaceship& owner): mWeapon{}, mOwner{owner}, mWeaponOffsetPosition{0.f, 0.f}, mWeaponDistanceFromCenter{0.0f}, mWeaponOffsetRotation { sf::degrees(0.f) }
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

		void WeaponHandlerComponent::equipWeapon(weak<Weapon> weapon)
		{
			shared<Weapon> weaponPtr = weapon.lock();
			if(!weaponPtr)
				return;

			// position the weapon relative to the spaceship
			float ownerSize = mOwner.getSprite().getLocalBounds().size.y * 0.5f;
			float weaponSize = weaponPtr->getSprite().getLocalBounds().size.y * 0.5f;

			mWeaponDistanceFromCenter = ownerSize + weaponSize;

			// the weapon should have the same direction from the spaceship
			mWeaponOffsetRotation = mOwner.getForwardDirectionOffset(); // add the weapon forward direction offset if needed

			weaponPtr->setTeamId(mOwner.getTeamId());
			mWeapon = weaponPtr;
		}

		// make this a template later
		void WeaponHandlerComponent::initWeapon()
		{
			weak<Weapon> weapon = mOwner.getLevel().lock()->spawnActor<BlueLaserWeapon>(std::static_pointer_cast<Spaceship>(mOwner.getWeakFromThis().lock()));
			equipWeapon(weapon);
		}
}