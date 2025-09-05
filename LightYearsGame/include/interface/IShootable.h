#pragma once
namespace ly
{
	class IShootable
	{
	public:
		virtual ~IShootable() = default;
		virtual void shoot() = 0;

		virtual bool canShoot() const = 0;
		virtual bool isActive() const = 0;

		virtual void setFireRate(float fireRate) = 0;
		virtual float getFireRate() const = 0;
		virtual float getDamage() const = 0;
	};
}