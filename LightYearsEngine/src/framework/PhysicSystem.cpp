#include "framework/PhysicSystem.h"
#include "framework/Actor.h"

#include <box2d/box2d.h>
#include <typeinfo>
namespace ly
{

	// scale is by default in meters so we make it centimeters
	PhysicSystem::PhysicSystem()
	{
		initialize();
	}

	void PhysicSystem::initialize()
	{
		mPendingRemoveListeners.clear();
		mPhysicScale = 0.01f;
		b2WorldDef mWorldDef = b2DefaultWorldDef();
		mWorldDef.gravity.x = 0.f;
		mWorldDef.gravity.y = 0.f;
		mWorldId = b2CreateWorld(&mWorldDef);
	}

	void PhysicSystem::cleanUp()
	{
		mPendingRemoveListeners.clear();
		mPhysicScale = 1.f;
		b2DestroyWorld(mWorldId);
	}

	PhysicSystem& PhysicSystem::resetInstance()
	{
		PhysicSystem& instance = getInstance();
		instance.cleanUp();
		instance.initialize();
		return instance;
	}

	PhysicSystem& PhysicSystem::getInstance()
	{
		static PhysicSystem instance;
		return instance;
	}

	b2BodyId PhysicSystem::addListener(Actor* listener)
	{
		if(listener->isPendingDestroy() || B2_IS_NULL(mWorldId))
			return b2_nullBodyId;

		b2BodyDef bodyDef = b2DefaultBodyDef();
		bodyDef.type = b2_dynamicBody;
		bodyDef.userData = (void*)(listener);

		sf::FloatRect bounds = listener->getGlobalBounds();
		bodyDef.position.x = (bounds.position.x + bounds.size.x / 2.f) * mPhysicScale;
		bodyDef.position.y = (bounds.position.y + bounds.size.y / 2.f) * mPhysicScale;
		//sf::Vector2f pos = listener->getActorLocation();
		//bodyDef.position.x = pos.x * mPhysicScale; // ony use getActorLocation if the pivot is center
		//bodyDef.position.y = pos.y * mPhysicScale;

		float rad = listener->getActorRotation().asRadians();
		bodyDef.rotation.c = std::cos(rad);
		bodyDef.rotation.s = std::sin(rad);

		b2BodyId bodyId = b2CreateBody(mWorldId, &bodyDef);

		b2Polygon dynamicBox = b2MakeBox(bounds.size.x / 2.f * mPhysicScale, bounds.size.y / 2.f * mPhysicScale);

		b2ShapeDef shape = b2DefaultShapeDef();
		shape.density = 1.0f;
		shape.material.friction = .3f;
		shape.isSensor = false;
		shape.enableContactEvents = true; // this was FALSE BY DEFAULT I SPENT 3HOURS READING THE MANUAL ITS NOT EVEN MENTIONED !!!!!

		b2ShapeId shapeId = b2CreatePolygonShape(bodyId, &shape, &dynamicBox);
		if(!b2Shape_IsValid(shapeId))
			throw std::runtime_error("shape is not valid");
		b2Body_EnableSleep(bodyId, false);

		//LOG("Created physics body - ID: %d, World: %d", bodyId.index1, bodyId.world0);
		//LOG("Physics body created successfully: %s", B2_IS_NULL(bodyId) ? "NO" : "YES");
		//LOG("listener added %s", typeid(listener).name());

		//LOG("Actor sprite pos: (%.2f, %.2f)", listener->getSprite().getPosition().x, listener->getSprite().getPosition().y);
		//LOG("Physics body pos: (%.3f, %.3f)", b2Body_GetPosition(bodyId).x, b2Body_GetPosition(bodyId).y);
		//float boxWidth = bounds.size.x / 2.f * mPhysicScale;
		//float boxHeight = bounds.size.y / 2.f * mPhysicScale;
		//LOG("Physics box size: %.3f x %.3f", boxWidth * 2, boxHeight * 2); 
		//LOG("Physics scale: %.4f", mPhysicScale);

		return bodyId;
	}

	void PhysicSystem::removeListener(b2BodyId toRemove)
	{
		mPendingRemoveListeners.insert(toRemove);
	}

	void PhysicSystem::processPendingRemoveListeners()
	{
		for(b2BodyId body : mPendingRemoveListeners)
		{
			if(b2Body_IsValid(body))
				b2DestroyBody(body);
		}
		mPendingRemoveListeners.clear();
	}

	float PhysicSystem::getPhysicScale() const
	{
		return mPhysicScale;
	}

	void PhysicSystem::update(float deltaTime)
	{

		processPendingRemoveListeners();
		b2World_Step(mWorldId, deltaTime, 4);

		b2ContactEvents contactEvents = b2World_GetContactEvents(mWorldId);

		for(int i = 0; i < contactEvents.beginCount; ++i)
		{
			b2ContactBeginTouchEvent* beginEvent = contactEvents.beginEvents + i;
			handleContactBegin(beginEvent->shapeIdA, beginEvent->shapeIdB);
		}

		for(int i = 0; i < contactEvents.endCount; ++i)
		{
			//LOG("contactEvents end");
			b2ContactEndTouchEvent* endEvent = contactEvents.endEvents + i;
			handleContactEnd(endEvent->shapeIdA, endEvent->shapeIdB);
		}
	}

	void PhysicSystem::handleContactBegin(b2ShapeId shapeIdA, b2ShapeId shapeIdB)
	{
		b2BodyId bodyA = b2Shape_GetBody(shapeIdA);
		b2BodyId bodyB = b2Shape_GetBody(shapeIdB);

		Actor* actorA = static_cast<Actor*>(b2Body_GetUserData(bodyA));
		Actor* actorB = static_cast<Actor*>(b2Body_GetUserData(bodyB));

		if(actorA && !actorA->isPendingDestroy())
		{
			actorA->onActorBeginOverlap(actorB);
		}
		if(actorB && !actorB->isPendingDestroy())
		{
			actorB->onActorBeginOverlap(actorA);
		}
	}

	void PhysicSystem::handleContactEnd(b2ShapeId shapeIdA, b2ShapeId shapeIdB)
	{
		if(!b2Shape_IsValid(shapeIdA) || !b2Shape_IsValid(shapeIdB)) return;

		b2BodyId bodyA = b2Shape_GetBody(shapeIdA);
		b2BodyId bodyB = b2Shape_GetBody(shapeIdB);
		Actor* actorA = static_cast<Actor*>(b2Body_GetUserData(bodyA));
		Actor* actorB = static_cast<Actor*>(b2Body_GetUserData(bodyB));

		if(actorA && !actorA->isPendingDestroy())
		{
			actorA->onActorEndOverlap(actorB);
		}
		if(actorB && !actorB->isPendingDestroy())
		{
			actorB->onActorEndOverlap(actorA);
		}
	}

}