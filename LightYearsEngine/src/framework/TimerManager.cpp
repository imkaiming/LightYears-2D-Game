#include "framework/TimerManager.h"

#include <algorithm>
#include <functional>

namespace ly
{
	Timer::Timer(weak<Object> weakObject, std::function<void()> callback, float duration, bool repeat):
		mListener{weakObject,callback}, mDuration{duration}, mRepeat{repeat}, mTimeCounter{0.0f}, mIsExpired{false}
	{

	}

	TimerManager::TimerManager(): mTimers{}
	{
	}

	void Timer::tickTime(float deltaTime)
	{
		if(expired()) return;
		mTimeCounter += deltaTime;
		if(mTimeCounter >= mDuration)
		{
			mListener.second();
			if(mRepeat)
				mTimeCounter = 0.f;
			else
			{
				setExpired();
			}
		}
	}

	bool Timer::expired() const
	{
		//auto obj = mListener.first.lock();
		//if(!obj) return true;
		return mIsExpired || mListener.first.expired() || mListener.first.lock()->isPendingDestroy();
	}

	void Timer::setExpired()
	{
		mIsExpired = true;
	}

	unique<TimerManager> TimerManager::timerManager{nullptr};

	TimerManager& TimerManager::get()
	{
		if(!timerManager)
		{
			timerManager = std::move(unique<TimerManager>(new TimerManager{}));
		}
		return *timerManager;
	}

	void TimerManager::updateTimer(float deltaTime)
	{
		for(Timer& timer : mTimers)
			timer.tickTime(deltaTime);
		std::ranges::remove_if(mTimers.begin(), mTimers.end(), [](const Timer& t) { return t.expired(); });
	}
}
