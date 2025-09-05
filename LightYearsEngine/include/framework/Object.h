#pragma once

namespace ly
{
	class Object
	{
	public:
		Object();
		~Object();

		void toDestroy();
		bool IsPendingDestroy() const;

	private:
		bool mIsPendingDestroy;
	};
}