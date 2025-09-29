#pragma once
#include <functional>

#include "framework/Core.h"
//#include "framework/Object.h"

// delegaes enable loose coupling and flexible event handling and customizable behavior
namespace ly
{
	class Object;
	template<typename... Args>
	class Delegate
	{
	public:
		template<typename ClassName>
		void addListener(weak<Object> obj, void(ClassName::* callback)(Args...))
		{
			std::function<bool(Args...)> function = [obj, callback](Args... args)->bool
			{
				if(!obj.expired())
				{
					(static_cast<ClassName*>(obj.lock().get())->*callback)(args...);
					return true;
				}
				return false;
			};

			mCallbacks.push_back(function);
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