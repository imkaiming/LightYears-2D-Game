#pragma once
#include <memory>

#include "framework/Core.h"
//#include "framework/Delegate.h"

namespace ly
{
	class Object : public std::enable_shared_from_this<Object>
	{
	public:
		Object();
		virtual ~Object() = default;

		virtual void toDestroy();
		bool isPendingDestroy() const;

		weak<Object> getWeakFromThis() ;
		weak<const Object> getWeakFromThis() const ;
		//Delegate<Object*> onDestroy;
	private:
		bool mIsPendingDestroy;
	};
}