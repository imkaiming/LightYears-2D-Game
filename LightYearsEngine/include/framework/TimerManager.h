#pragma once
#include "framework/Core.h"
#include "framework/Object.h"
#include <functional>

namespace ly
{
    struct Timer
    {
    public:
        Timer(weak<Object> weakObject, std::function<void()> callback, float duration, bool repeat);
        void tickTime(float deltaTime);
        bool expired() const;
        void setExpired();

    private:
        std::pair<weak<Object>, std::function<void()>> mListener;
        float mDuration, mTimer, mTimeCounter;
        bool mRepeat, mIsExpired;
    };

    class TimerManager
    {
    public:
        static TimerManager& get();

        template <typename ClassName>
        void setTimer(weak<Object> weakObject, void (ClassName::*callback)(), float duration, bool repeat = false)
        {
            mTimers.push_back(
                Timer(weakObject, [=]() {
                    (std::dynamic_pointer_cast<ClassName>(weakObject.lock()).get()->*callback)();
                }, duration, repeat));
        }

        void updateTimer(float deltaTime);

    protected:
        TimerManager();

    private:
        static unique<TimerManager> timerManager;
        List<Timer> mTimers;
    };
}