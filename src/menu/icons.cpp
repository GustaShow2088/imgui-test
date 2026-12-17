#include "icons.h"
#include <cmath>

namespace Icons {
	void DrawAimbot(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness) {
		if (!draw || size <= 0.0f) return;

		const float s = size / 24.0f;
		const float t = thickness > 0.0f ? thickness : 2.0f;
		auto pt = [&](float x, float y) -> ImVec2 {
			return ImVec2(center.x + (x - 12.0f) * s, center.y + (y - 12.0f) * s);
			};

		draw->AddCircle(center, 8.0f * s, color, 40, t);
		draw->AddCircle(center, 2.6f * s, color, 28, t);

		draw->AddLine(pt(12.0f, 2.0f), pt(12.0f, 6.2f), color, t);
		draw->AddLine(pt(12.0f, 17.8f), pt(12.0f, 22.0f), color, t);
		draw->AddLine(pt(2.0f, 12.0f), pt(6.2f, 12.0f), color, t);
		draw->AddLine(pt(17.8f, 12.0f), pt(22.0f, 12.0f), color, t);
	}

	void DrawEye(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness) {
		if (!draw || size <= 0.0f) return;

		const float s = size / 24.0f;
		const float t = thickness > 0.0f ? thickness : 2.0f;
		auto pt = [&](float x, float y) -> ImVec2 {
			return ImVec2(center.x + (x - 12.0f) * s, center.y + (y - 12.0f) * s);
			};

		ImVec2 left = pt(2.2f, 12.0f);
		ImVec2 right = pt(21.8f, 12.0f);

		draw->AddBezierCubic(left, pt(5.5f, 5.5f), pt(18.5f, 5.5f), right, color, t, 36);
		draw->AddBezierCubic(right, pt(18.5f, 18.5f), pt(5.5f, 18.5f), left, color, t, 36);
		draw->AddCircle(center, 3.1f * s, color, 28, t);
	}

	void DrawMisc(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness) {
		if (!draw || size <= 0.0f) return;

		const float s = size / 24.0f;
		const float t = thickness > 0.0f ? thickness : 2.0f;
		const float box = 6.6f * s;
		const float gap = 2.8f * s;
		const float r = 2.0f * s;

		float total = box * 2.0f + gap;
		float x0 = center.x - total * 0.5f;
		float y0 = center.y - total * 0.5f;

		for (int row = 0; row < 2; row++) {
			for (int col = 0; col < 2; col++) {
				float bx = x0 + col * (box + gap);
				float by = y0 + row * (box + gap);
				draw->AddRect(
					ImVec2(bx, by),
					ImVec2(bx + box, by + box),
					color,
					r,
					ImDrawFlags_RoundCornersAll,
					t
				);
			}
		}
	}

	void DrawSettings(ImDrawList* draw, ImVec2 center, float size, ImU32 color, float thickness) {
		if (!draw || size <= 0.0f) return;

		const float s = size / 24.0f;
		const float t = thickness > 0.0f ? thickness : 2.0f;
		const float pi = 3.14159265f;

		const int teeth = 6;
		const float outerR = 9.2f * s;
		const float innerR = 6.5f * s;
		const float step = (2.0f * pi) / teeth;

		draw->AddCircle(center, innerR, color, 40, t);
		draw->AddCircle(center, 2.8f * s, color, 28, t);

		for (int i = 0; i < teeth; i++) {
			float a = (i * step) - (pi * 0.5f);
			float a1 = a - step * 0.14f;
			float a2 = a + step * 0.14f;

			ImVec2 p1(center.x + cosf(a1) * (innerR - 0.3f * s), center.y + sinf(a1) * (innerR - 0.3f * s));
			ImVec2 p2(center.x + cosf(a1) * outerR, center.y + sinf(a1) * outerR);
			ImVec2 p3(center.x + cosf(a2) * outerR, center.y + sinf(a2) * outerR);
			ImVec2 p4(center.x + cosf(a2) * (innerR - 0.3f * s), center.y + sinf(a2) * (innerR - 0.3f * s));

			draw->AddLine(p1, p2, color, t);
			draw->AddLine(p2, p3, color, t);
			draw->AddLine(p3, p4, color, t);
		}
	}
}