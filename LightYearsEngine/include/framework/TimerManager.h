#pragma once
#include "framework/Core.h"
#include "framework/Object.h"


namespace ly
{
	class TimerManager
	{
	public :
		static TimerManager& get();
		template<typename ClassName>
		void setTimer(weak<Object> weakObject, void(ClassName::* callback)(), float duration, bool repeat = false)
		{

		}
	protected:
		TimerManager();
	private:
		static unique<TimerManager> timerManager;

	 };
}