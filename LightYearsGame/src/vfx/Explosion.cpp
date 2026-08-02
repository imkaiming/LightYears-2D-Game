#include "vfx/Explosion.h"
#include "framework/Level.h"
#include "vfx/Particle.h"
#include "framework/Utility.h"

namespace ly
{
	Explosion::Explosion(int particleAmount, float lifeTimeMin, float lifeTimeMax, float sizeMin, float sizeMax,
						 float speedMin, float speedMax, const List<const char*> textureKey, const sf::Color &particleColor):
		mParticleAmount{particleAmount}, mLifeTimeMin{lifeTimeMin}, mLifeTimeMax{lifeTimeMax}, mSizeMin{sizeMin},
		mSizeMax{sizeMax}, mSpeedMin{speedMin}, mSpeedMax{speedMax}, mTextureKey{textureKey}, mParticleColor{particleColor}

	{
	}

	void Explosion::spawnExplosion(weak<Level> level, const sf::Vector2f position)
	{
		if(level.expired())
			return;

		for(int i = 0; i < mParticleAmount; ++i)
		{
			const char* textureKey = mTextureKey.at((int)randomRange(0, mTextureKey.size()));
			weak<Particle> particle = level.lock()->spawnActor<Particle>(textureKey);

			particle.lock()->randomLifeTime(mLifeTimeMin, mLifeTimeMax);
			particle.lock()->setActorLocation(position);
			particle.lock()->randomSize(mSizeMin, mSizeMax);
			particle.lock()->randomVelocity(mSpeedMin, mSpeedMax);
			particle.lock()->getSprite().setColor(mParticleColor);
		}
	}

}
