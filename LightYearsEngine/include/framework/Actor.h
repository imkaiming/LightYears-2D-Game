#pragma once


namespace ly
{
	class Level;
	class Actor
	{
	public:
		Actor(Level* mMasterLevel);
		~Actor();

		void beginPlayInternal();
		virtual void beginPlay();
		virtual void tick(float deltaTime);

	private:
		Level* mMasterLevel;
		bool mBeginPlay;
	};
}