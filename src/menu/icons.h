#pragma once
#include "imgui.h"

namespace Icons {
	void DrawAimbot(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness = 2.0f);
	void DrawEye(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness = 2.0f);
	void DrawMisc(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness = 2.0f);
	void DrawSettings(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness = 2.0f);
}