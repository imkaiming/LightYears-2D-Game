#pragma once

//#include <cstddef>



namespace ly
{

	//\\ ** WEAPON CONFIG ** //\\

	enum class WeaponType
	{
		BlueLaser
		// Rocket
		// add more in the future.
	};

	struct BlueLaserBulletConfig
	{
		const char* textureKey = AssetKey::Texture::BLUELASER;
		float speed = 1500.f; 
	};

	struct BlueLaserWeaponConfig
	{
		int ammoMag = 100;
		//float bulletSpeed = 1500.f;
		//const char* bulletTextureKey = AssetKey::Texture::BLUELASER;

		const char* textureKey = AssetKey::Texture::GUN00; //const char* weaponTextureKey = "texture.gun00";	
		float fireRate = 0.2f;
		float damage = 20.f;
		std::size_t poolSize = 50;
		BlueLaserBulletConfig bulletConfig;
	};

	struct WeaponConfig
	{
		WeaponType type = WeaponType::BlueLaser;
		BlueLaserWeaponConfig blueLaser;
	};
}