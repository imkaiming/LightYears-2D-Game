#pragma once

namespace ly
{
	class Object
	{
	public:
		Object();
		~Object();

		virtual void toDestroy();
		bool isPendingDestroy() const;

	private:
		bool mIsPendingDestroy;
	};
}