#pragma once
#include "framework/Core.h"

#include <box2d/id.h>
#include <box2d/types.h>


class b2BodyId;
class b2World;

struct b2BodyIdHash
{
	std::size_t operator()(const b2BodyId& id) const noexcept
	{
		uint64_t key = (static_cast<uint64_t>(id.index1) << 32) ^
			(static_cast<uint64_t>(id.world0) << 16) ^
			static_cast<uint64_t>(id.generation);
		return std::hash<uint64_t>{}(key);
	}
};

struct b2BodyIdEqual
{
	bool operator()(const b2BodyId& a, const b2BodyId& b) const noexcept
	{
		return a.index1 == b.index1 &&
			a.world0 == b.world0 &&
			a.generation == b.generation;
	}
};

//int32_t index1;
//uint16_t world0;
//uint16_t generation;

namespace ly
{
	class Actor;
	class PhysicSystem
	{
	public:
		static PhysicSystem& getInstance();

		b2BodyId addListener(Actor* listener);
		void removeListener(b2BodyId toRemove);

		float getPhysicScale() const;
		void update(float deltaTime);

		static PhysicSystem& resetInstance();

	private:
		void processPendingRemoveListeners();
		void handleContactBegin(b2ShapeId shapeIdA, b2ShapeId shapeIdB);
		void handleContactEnd(b2ShapeId shapeIdA, b2ShapeId shapeIdB);

		void cleanUp();
		void initialize();

		PhysicSystem();
		~PhysicSystem() = default;

		float mPhysicScale;
		b2WorldId mWorldId;
		Set<b2BodyId, b2BodyIdHash, b2BodyIdEqual> mPendingRemoveListeners;

	};
}