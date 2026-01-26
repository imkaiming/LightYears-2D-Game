#include "Enemy/EnemySpaceship.h"


namespace ly
{
	EnemySpaceship::EnemySpaceship(weak<Level> level, const char* mTextureKey, float collisionDamage):
		Spaceship{level, mTextureKey, 50.f}, mCollisionDamage{collisionDamage}
	{
		setTeamId(getEnemyTeamId());
		setForwardDirectionOffset(sf::degrees(-180.0f));
	}

	void EnemySpaceship::tick(float deltaTime)
	{
		Spaceship::tick(deltaTime);
		if(isOutOfWindowBounds((getGlobalBounds().size).length()))
		{
			toDestroy();
		}
	}

	void EnemySpaceship::OnActorBeginOverlap(Actor* other)
	{
		Spaceship::onActorBeginOverlap(other);

		if(isOtherHostile(other))
		{
			other->damageTaken(mCollisionDamage);
		}
	}

}