#pragma once
#include <functional>

#include "framework/Core.h"

// MulticastDelegate
// delegates enable loose coupling and flexible event handling and customizable behavior
// have a little overhead concerning performance

namespace ly
{
	class Object; // using pointers here

	template<typename... Args>
	class Delegate
	{
	public:
		template<typename ClassName>
		void addListener(weak<Object> obj, void(ClassName::* callback)(Args...))
		{
			mCallbacks.emplace_back([obj, callback](Args... args)->bool
			{
				if(!obj.expired())
				{
					(static_cast<ClassName*>(obj.lock().get())->*callback)(args...);
					return true;
				}
				return false;
			});
		}

		void broadcast(Args... args)
		{
			for(auto iter = mCallbacks.begin(); iter != mCallbacks.end();)
			{
				if((*iter)(args...))
				{
					++iter;
				} else
				{
					iter = mCallbacks.erase(iter);
				}
			}
		}

	private:
		List<std::function<bool(Args...)>> mCallbacks;
	};

}