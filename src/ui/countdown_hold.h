#pragma once
#include <cstdint>

namespace RuptureTimer
{
	// The whole seconds a countdown shows. Floors, and ignores one sample that
	// puts the time back up by a single second (the next sample is believed).
	// A bigger jump, or a new `key` (another phase), shows at once.
	class CountdownHold
	{
	public:
		// `sample` changes when new data arrives; between samples `seconds` may
		// still run down.
		int Update(float seconds, uint32_t key, uint32_t sample)
		{
			const int whole = seconds > 0.0f ? static_cast<int>(seconds) : 0;
			if (key == m_key && m_shown >= 0 && whole == m_shown + 1)
			{
				if (!m_holding && sample != m_sample)
				{
					m_holding = true;
					m_sample  = sample;
				}
				if (m_holding && sample == m_sample)
					return m_shown;
			}
			m_holding = false;
			m_key     = key;
			m_sample  = sample;
			m_shown   = whole;
			return whole;
		}

		void Reset() { *this = CountdownHold(); }

	private:
		int      m_shown   = -1;
		uint32_t m_key     = 0;
		uint32_t m_sample  = 0;
		bool     m_holding = false;
	};
}
