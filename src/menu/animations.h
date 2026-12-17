#pragma once
#include "imgui.h"

namespace Animations {
	float Clamp01(float v);
	float EaseOutCubic(float t);
	float Approach(float current, float target, float speed, float dt);
	ImU32 LerpColor(ImU32 a, ImU32 b, float t);
}