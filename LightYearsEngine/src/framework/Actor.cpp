#include "framework/Actor.h"
#include "framework/Level.h"
#include "framework/Utility.h"

#include <box2d/box2d.h>

namespace ly
{
	Actor::Actor(weak<Level>  level, const char* textureKey):
		mLevel{level},
		mTexture{AssetCache::getInstance().loadTexture(AssetLookUp::getInstance().getResource(textureKey))},
		mBeginPlay{false},
		mSprite{*mTexture},
		mPhysicEnable{false},
		mPhysicBody{b2_nullBodyId},
		mTextureKey{textureKey},
		mTeamId{getNeutralTeamId()}
	{
		setTexture(mTexture);

	}

	Actor::Actor(Actor&& other) noexcept
		:mBeginPlay{other.mBeginPlay},
		mLevel{std::move(mLevel)},
		mPhysicEnable{other.mPhysicEnable},
		mTexture{std::move(other.mTexture)},
		mSprite{std::move(other.mSprite)},
		mPhysicBody{other.mPhysicBody},
		mTeamId{other.mTeamId}
	{
	}

	Actor::~Actor()
	{
		PhysicSystem::getInstance().removeListener(mPhysicBody);
	}

	void Actor::beginPlay()
	{
		if(!mBeginPlay)
		{
			mBeginPlay = true;
		}
	}

	void Actor::tick(float deltaTime)
	{
		if(isPendingDestroy()) return;
	}

	void Actor::toDestroy()
	{
		Object::toDestroy();
		setEnablePhysic(false);
	}

	void Actor::render(sf::RenderWindow& window)
	{
		if(isPendingDestroy()) return;
		window.draw(mSprite);
	}

	void Actor::setTexture(shared<sf::Texture> texture)
	{
		mSprite.setTexture(*mTexture);

		int textureWidth = mTexture->getSize().x;
		int textureHeight = mTexture->getSize().y;
		mSprite.setTextureRect(sf::IntRect(sf::Vector2i{0,0}, sf::Vector2i{textureWidth,textureHeight}));
		centerPivot();
	}

	const char* Actor::getTextureKey() const
	{
		return mTextureKey;
	}

	void Actor::setActorLocation(const sf::Vector2f& location)
	{
		mSprite.setPosition(location);
		updatePhysicBodyTransform();
	}

	void Actor::setActorRotation(const sf::Angle rotation)
	{
		mSprite.setRotation(rotation);
		updatePhysicBodyTransform();
	}

	void Actor::addActorLocationOffset(const sf::Vector2f& offset)
	{
		setActorLocation(getActorLocation() + offset);
	}

	void Actor::addActorRotationOffset(const sf::Angle offset)
	{
		setActorRotation(getActorRotation() + offset);
	}

	sf::Vector2f Actor::getActorLocation()const
	{
		return mSprite.getPosition();
	}

	sf::Angle Actor::getActorRotation() const
	{
		return mSprite.getRotation();
	}

	sf::Vector2f Actor::getActorForwardDirection() const
	{
		return rotationToVector(getActorRotation().asDegrees() - 90);
	}

	sf::Vector2f Actor::getActorRightDirection() const
	{
		return rotationToVector(getActorRotation().asDegrees());
	}

	void Actor::centerPivot()
	{
		mSprite.setOrigin(mSprite.getLocalBounds().getCenter());
	}

	sf::Vector2u Actor::getWindowSize() const
	{
		return mLevel.lock()->getWindowSize();
	}

	weak<Level> Actor::getLevel() const
	{
		return mLevel;
	}

	sf::FloatRect Actor::getGlobalBounds() const
	{
		return mSprite.getGlobalBounds();
	}

	bool Actor::isOutOfWindowBounds() const
	{
		float windowWidth = mLevel.lock()->getWindowSize().x;
		float windowHeight = mLevel.lock()->getWindowSize().y;

		float actorWidth = mSprite.getGlobalBounds().size.x;
		float actorHeight = mSprite.getGlobalBounds().size.y;

		float posX = getActorLocation().x;
		float posY = getActorLocation().y;

		//LOG("posX = %.f", posX);
		//LOG("posY = %.f", posY);

		if(posX < -actorWidth || posX > windowWidth + actorWidth)
			return true;

		if(posY < -actorHeight || posY > windowHeight + actorHeight)
			return true;
		return false;
	}

	sf::Sprite& Actor::getSprite()
	{
		return mSprite;
	}

	const sf::Sprite& Actor::getSprite() const { return mSprite; }

	void Actor::setEnablePhysic(bool enable)
	{
		mPhysicEnable = enable;
		if(mPhysicEnable && B2_IS_NULL(mPhysicBody))
		{
			mPhysicBody = PhysicSystem::getInstance().addListener(this);

		} else if(!mPhysicEnable && B2_IS_NON_NULL(mPhysicBody))
		{
			PhysicSystem::getInstance().removeListener(mPhysicBody);
			mPhysicBody = b2_nullBodyId;
		}
	}

	void Actor::updatePhysicBodyTransform()
	{
		if(B2_IS_NON_NULL(mPhysicBody))
		{
			float physicScale = PhysicSystem::getInstance().getPhysicScale();
			b2Vec2 position{getActorLocation().x * physicScale, getActorLocation().y * physicScale};

			sf::Vector2 vectRotation = rotationToVector(getActorRotation().asDegrees());
			b2Rot rotation{vectRotation.x, vectRotation.y};
			//LOG("position x = %f, position x = %f", position.x, position.y);
			b2Body_SetTransform(mPhysicBody, position, rotation);
		}
	}

	void Actor::onActorBeginOverlap(Actor* actor)
	{
		//if()
		//LOG("begin overlap");
	}

	void Actor::onActorEndOverlap(Actor* actor)
	{
		//LOG("end overlap");
	}

	bool Actor::isOtherHostile(Actor* other) const
	{
		if(getTeamId() == getNeutralTeamId() || other->getTeamId() == getNeutralTeamId())
		{
			return false;
		}

		return getTeamId() != other->getTeamId();
	}

	void Actor::damageTaken(float amount) {}
}