#include "framework/Object.h"


namespace ly
{
	Object::Object():
		mIsPendingDestroy{false}
	{

	}
	//Object::~Object()
	//{
	//	//LOG("object destroy");
	//}

	void Object::toDestroy()
	{
		mIsPendingDestroy = true;
		//onDestroy.broadcast(this);
	}

	// we dont want to destroy right away the object cause 
	// we dont want to mess with the current loop iteration
	// it'll be called the next tick
	bool Object::isPendingDestroy() const
	{
		return mIsPendingDestroy;
	}

	weak<Object> Object::getWeakFromThis() 
	{
		return weak_from_this();
	}

	weak<const Object> Object::getWeakFromThis() const
	{
		return weak_from_this();

	}
}