#pragma once

//#include <cstddef>


namespace ly
{
	enum class WeaponType
	{
		BlueLaser
		// Rocket
		// add more in the future.
	};

	struct BlueLaserWeaponSpec
	{
		const char* weaponTextureKey = AssetKey::Texture::GUN00; //const char* weaponTextureKey = "texture.gun00";	
		const char* bulletTextureKey = AssetKey::Texture::BLUELASER;

		float fireRate = 0.2f;
		float damage = 20.f;
		int ammoMag = 100;
		float bulletSpeed = 1500.f;
		std::size_t poolSize = 50;

	};

	struct WeaponSpec
	{
		WeaponType type = WeaponType::BlueLaser;
		BlueLaserWeaponSpec blueLaser{};
	};
}