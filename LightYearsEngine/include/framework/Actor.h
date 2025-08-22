#pragma once
#include "framework/Object.h"

namespace ly
{
	class Level;
	class Actor : public Object
	{
	public:
		Actor(Level* mMasterLevel);
		Actor(Actor&& other) noexcept;
		~Actor();


		void beginPlayInternal();
		virtual void beginPlay();
		virtual void tick(float deltaTime);

	private:
		Level* mMasterLevel;
		bool mBeginPlay;
	};
}