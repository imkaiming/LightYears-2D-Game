#include "framework/Object.h"
//#include "framework/Core.h"


namespace ly
{
	Object::Object():
		mIsPendingDestroy{false}
	{

	}
	Object::~Object()
	{
		//LOG("object destroy");
	}

	void Object::toDestroy()
	{
		mIsPendingDestroy = true;
	}

	// we dont want to destroy right away the object cause 
	// we dont want to mess with the current loop iteration
	// it'll be called the next tick
	bool Object::isPendingDestroy() const
	{
		return mIsPendingDestroy;
	}
}