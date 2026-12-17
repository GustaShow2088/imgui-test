#include "animations.h"
#include <algorithm>

namespace Animations {
	float Clamp01(float v) {
		return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v);
	}

	float EaseOutCubic(float t) {
		t = Clamp01(t);
		float inv = 1.0f - t;
		return 1.0f - (inv * inv * inv);
	}

	float Approach(float current, float target, float speed, float dt) {
		if (dt <= 0.0f) return target;
		float factor = 1.0f - expf(-speed * dt);
		return current + (target - current) * Clamp01(factor);
	}

	static unsigned char LerpByte(unsigned char a, unsigned char b, float t) {
		float v = (float)a + ((float)b - (float)a) * Clamp01(t);
		return (unsigned char)(v < 0.0f ? 0.0f : (v > 255.0f ? 255.0f : v));
	}

	ImU32 LerpColor(ImU32 a, ImU32 b, float t) {
		unsigned char ar = (a >> IM_COL32_R_SHIFT) & 0xFF;
		unsigned char ag = (a >> IM_COL32_G_SHIFT) & 0xFF;
		unsigned char ab = (a >> IM_COL32_B_SHIFT) & 0xFF;
		unsigned char aa = (a >> IM_COL32_A_SHIFT) & 0xFF;

		unsigned char br = (b >> IM_COL32_R_SHIFT) & 0xFF;
		unsigned char bg = (b >> IM_COL32_G_SHIFT) & 0xFF;
		unsigned char bb = (b >> IM_COL32_B_SHIFT) & 0xFF;
		unsigned char ba = (b >> IM_COL32_A_SHIFT) & 0xFF;

		return IM_COL32(
			LerpByte(ar, br, t),
			LerpByte(ag, bg, t),
			LerpByte(ab, bb, t),
			LerpByte(aa, ba, t)
		);
	}
}