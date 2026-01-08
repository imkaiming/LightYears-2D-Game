#pragma once
#include <string>
#include "VFX/Particle.h"
#include "framework/Core.h"
#include "framework/Utility.h"

namespace ly
{
	class Explosion
	{
	public:
		Explosion(int particleAmount = 20,
				  float lifeTimeMin = 0.1f,
				  float lifeTimeMax = 0.4f,
				  float sizeMin = 0.5f,
				  float sizeMax = 2.f,
				  float speedMin = 400.f,
				  float speedMax = 600.f,
				  const List<const char*> textureKey = {
			AssetKey::Texture::EXPLOSION1,
			AssetKey::Texture::EXPLOSION2,
			AssetKey::Texture::EXPLOSION3},
			const sf::Color& particleColor = sf::Color{255, 128, 0, 255}

			);

		void spawnExplosion(weak<Level> level, const sf::Vector2f position);
	private:
		int mParticleAmount;
		float mLifeTimeMin, mLifeTimeMax, mSpeedMin, mSpeedMax, mSizeMin, mSizeMax;
		List<const char*> mTextureKey;
		sf::Color mParticleColor;
		//List<Particle> mParticles;
	};
}