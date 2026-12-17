#include "widgets.h"
#include "animations.h"
#include "fonts.h"
#include "imgui_internal.h"
#include <string>
#include <cstdio>
#include <cmath>

namespace Widgets {
	bool CheckBox(const char* id, bool* v, float size) {
		if (!v) return false;

		ImGuiWindow* window = ImGui::GetCurrentWindow();
		if (window->SkipItems) return false;

		ImDrawList* draw = ImGui::GetWindowDrawList();
		const float dt = ImGui::GetIO().DeltaTime;

		ImVec2 pos = ImGui::GetCursorScreenPos();
		ImRect rect(pos, ImVec2(pos.x + size, pos.y + size));

		ImGui::InvisibleButton(id, ImVec2(size, size));
		bool hovered = ImGui::IsItemHovered();
		bool clicked = ImGui::IsItemClicked();
		if (clicked) {
			*v = !(*v);
		}

		ImGuiID idCheck = ImGui::GetID(id);
		ImGuiID idHover = ImGui::GetID((std::string(id) + "_chk_hov").c_str());

		float targetCheck = *v ? 1.0f : 0.0f;
		float animCheck = Animations::Approach(
			ImGui::GetStateStorage()->GetFloat(idCheck, targetCheck),
			targetCheck,
			18.0f,
			dt
		);
		ImGui::GetStateStorage()->SetFloat(idCheck, animCheck);

		float hoverAnim = Animations::Approach(
			ImGui::GetStateStorage()->GetFloat(idHover, hovered ? 1.0f : 0.0f),
			hovered ? 1.0f : 0.0f,
			15.0f,
			dt
		);
		ImGui::GetStateStorage()->SetFloat(idHover, hoverAnim);

		const float rounding = 5.0f;

		ImU32 offIdle = IM_COL32(32, 35, 42, 255);
		ImU32 offHover = IM_COL32(46, 50, 59, 255);
		ImU32 onCol = IM_COL32(238, 241, 246, 255);

		ImU32 bgCol = Animations::LerpColor(offIdle, offHover, hoverAnim);
		bgCol = Animations::LerpColor(bgCol, onCol, animCheck);

		draw->AddRectFilled(rect.Min, rect.Max, bgCol, rounding, ImDrawFlags_RoundCornersAll);

		if (animCheck > 0.02f) {
			float pad = size * 0.24f;
			float x0 = rect.Min.x + pad;
			float y0 = rect.Min.y + pad;
			float w = size - pad * 2.0f;
			float h = size - pad * 2.0f;

			ImVec2 p1(x0 + w * 0.08f, y0 + h * 0.54f);
			ImVec2 p2(x0 + w * 0.40f, y0 + h * 0.84f);
			ImVec2 p3(x0 + w * 0.96f, y0 + h * 0.18f);

			float t1 = (animCheck < 0.5f) ? (animCheck / 0.5f) : 1.0f;
			float t2 = (animCheck > 0.45f) ? ((animCheck - 0.45f) / 0.55f) : 0.0f;

			ImU32 checkCol = IM_COL32(15, 16, 20, (int)(animCheck * 255.0f));
			float strokeW = (size / 19.0f) * 2.2f;
			if (strokeW < 1.6f) strokeW = 1.6f;

			if (t1 > 0.01f) {
				ImVec2 midPt(p1.x + (p2.x - p1.x) * t1, p1.y + (p2.y - p1.y) * t1);
				draw->AddLine(p1, midPt, checkCol, strokeW);
			}
			if (t2 > 0.01f) {
				ImVec2 endPt(p2.x + (p3.x - p2.x) * t2, p2.y + (p3.y - p2.y) * t2);
				draw->AddLine(p2, endPt, checkCol, strokeW);
			}
		}

		return clicked;
	}

	bool SliderFloat(const char* id, const char* label, float* v, float vMin, float vMax, float width, const char* fmt) {
		if (!v || vMax <= vMin) return false;

		ImGuiWindow* window = ImGui::GetCurrentWindow();
		if (window->SkipItems) return false;

		ImDrawList* draw = ImGui::GetWindowDrawList();
		const float dt = ImGui::GetIO().DeltaTime;

		ImVec2 origin = ImGui::GetCursorScreenPos();
		const float labelH = 20.0f;
		const float trackH = 12.0f;

		ImVec2 trackMin(std::floor(origin.x), std::floor(origin.y + labelH + 8.0f));
		ImVec2 trackMax(std::floor(origin.x + width), std::floor(trackMin.y + trackH));
		float trackR = trackH * 0.5f;

		ImGui::SetCursorScreenPos(ImVec2(origin.x, trackMin.y - 3.0f));
		ImGui::InvisibleButton(id, ImVec2(width, trackH + 6.0f));

		bool hovered = ImGui::IsItemHovered();
		bool active = ImGui::IsItemActive();
		bool changed = false;

		if (active && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
			float mouseX = ImGui::GetIO().MousePos.x;
			float t = (mouseX - trackMin.x) / width;
			if (t < 0.0f) t = 0.0f;
			if (t > 1.0f) t = 1.0f;
			*v = vMin + (vMax - vMin) * t;
			changed = true;
		}

		float targetFrac = (*v - vMin) / (vMax - vMin);
		if (targetFrac < 0.0f) targetFrac = 0.0f;
		if (targetFrac > 1.0f) targetFrac = 1.0f;

		ImGuiID idFrac = ImGui::GetID((std::string(id) + "_slf").c_str());
		ImGuiID idHov = ImGui::GetID((std::string(id) + "_slh").c_str());

		float animFrac = Animations::Approach(
			ImGui::GetStateStorage()->GetFloat(idFrac, targetFrac),
			targetFrac,
			22.0f,
			dt
		);
		ImGui::GetStateStorage()->SetFloat(idFrac, animFrac);

		float animHov = Animations::Approach(
			ImGui::GetStateStorage()->GetFloat(idHov, (hovered || active) ? 1.0f : 0.0f),
			(hovered || active) ? 1.0f : 0.0f,
			16.0f,
			dt
		);
		ImGui::GetStateStorage()->SetFloat(idHov, animHov);

		if (Fonts::Subtitle) ImGui::PushFont(Fonts::Subtitle);
		draw->AddText(ImVec2(std::floor(origin.x), std::floor(origin.y)), IM_COL32(210, 216, 228, 255), label);

		char valBuf[32];
		snprintf(valBuf, sizeof(valBuf), fmt, *v);
		ImVec2 valSize = ImGui::CalcTextSize(valBuf);
		draw->AddText(ImVec2(std::floor(origin.x + width - valSize.x), std::floor(origin.y)), IM_COL32(242, 245, 250, 255), valBuf);
		if (Fonts::Subtitle) ImGui::PopFont();

		draw->AddRectFilled(trackMin, trackMax, IM_COL32(20, 22, 27, 255), trackR, ImDrawFlags_RoundCornersAll);
		ImU32 outerRim = Animations::LerpColor(IM_COL32(255, 255, 255, 24), IM_COL32(255, 255, 255, 52), animHov);
		draw->AddRect(trackMin, trackMax, outerRim, trackR, ImDrawFlags_RoundCornersAll, 1.0f);

		draw->PushClipRect(trackMin, trackMax, true);
		draw->AddRect(
			ImVec2(trackMin.x + 1.0f, trackMin.y + 1.0f),
			ImVec2(trackMax.x - 1.0f, trackMax.y - 1.0f),
			IM_COL32(0, 0, 0, 130),
			trackR,
			ImDrawFlags_RoundCornersAll,
			2.0f
		);

		float usableSpan = (width > trackH) ? (width - trackH) : width;
		float knobCenterX = trackMin.x + trackR + usableSpan * animFrac;
		float knobCenterY = trackMin.y + trackR;

		float fillEndX = (knobCenterX + trackR < trackMax.x) ? (knobCenterX + trackR) : trackMax.x;
		if (fillEndX > trackMin.x + 1.0f) {
			ImU32 fillCol = Animations::LerpColor(IM_COL32(62, 67, 79, 255), IM_COL32(84, 90, 105, 255), animHov);
			draw->AddRectFilled(trackMin, ImVec2(fillEndX, trackMax.y), fillCol, trackR, ImDrawFlags_RoundCornersAll);
		}

		draw->PopClipRect();

		float knobR = 7.5f + animHov * 0.8f;
		ImVec2 knobCenter(knobCenterX, knobCenterY);

		draw->AddCircleFilled(ImVec2(knobCenter.x + 1.0f, knobCenter.y + 1.5f), knobR + 0.5f, IM_COL32(0, 0, 0, 140), 28);
		draw->AddCircleFilled(knobCenter, knobR, IM_COL32(240, 244, 250, 255), 32);

		float innerR = knobR - 2.2f;
		if (innerR > 1.0f) {
			draw->AddCircleFilled(knobCenter, innerR, IM_COL32(198, 204, 214, 255), 28);
			draw->PushClipRect(
				ImVec2(knobCenter.x - innerR, knobCenter.y - innerR),
				ImVec2(knobCenter.x + innerR, knobCenter.y + innerR),
				true
			);
			const float step = 3.0f;
			for (float d = -innerR * 2.0f; d <= innerR * 2.0f; d += step) {
				draw->AddLine(
					ImVec2(knobCenter.x + d - innerR, knobCenter.y - innerR),
					ImVec2(knobCenter.x + d + innerR, knobCenter.y + innerR),
					IM_COL32(0, 0, 0, 32),
					1.0f
				);
			}
			draw->PopClipRect();
		}

		return changed;
	}

	bool ColorPickerPopup(const char* popupId, const char* title, float* rgba) {
		bool changed = false;

		ImGui::PushStyleColor(ImGuiCol_PopupBg, ImVec4(0.065f, 0.070f, 0.082f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.32f, 0.35f, 0.42f, 0.65f));
		ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.11f, 0.12f, 0.15f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.16f, 0.18f, 0.22f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.20f, 0.22f, 0.27f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.88f, 0.90f, 0.94f, 1.00f));
		ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(1.00f, 1.00f, 1.00f, 1.00f));

		ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, 10.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14.0f, 12.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8.0f, 8.0f));

		if (ImGui::BeginPopup(popupId)) {
			ImDrawList* pDraw = ImGui::GetWindowDrawList();
			ImVec2 pMin = ImGui::GetWindowPos();
			ImVec2 pMax = ImVec2(pMin.x + ImGui::GetWindowSize().x, pMin.y + ImGui::GetWindowSize().y);
			pDraw->AddLine(
				ImVec2(pMin.x + 10.0f, pMin.y + 1.0f),
				ImVec2(pMax.x - 10.0f, pMin.y + 1.0f),
				IM_COL32(255, 255, 255, 28),
				1.0f
			);

			if (Fonts::Tab) ImGui::PushFont(Fonts::Tab);
			ImGui::TextColored(ImVec4(0.96f, 0.97f, 0.99f, 1.00f), "%s", title);
			if (Fonts::Tab) ImGui::PopFont();

			// Barra de preview larga da cor selecionada
			ImVec2 prevPos = ImGui::GetCursorScreenPos();
			float prevW = 210.0f;
			float prevH = 20.0f;
			ImU32 curCol = ImGui::ColorConvertFloat4ToU32(ImVec4(rgba[0], rgba[1], rgba[2], rgba[3]));
			pDraw->AddRectFilled(prevPos, ImVec2(prevPos.x + prevW, prevPos.y + prevH), curCol, 6.0f, ImDrawFlags_RoundCornersAll);
			pDraw->AddRect(prevPos, ImVec2(prevPos.x + prevW, prevPos.y + prevH), IM_COL32(255, 255, 255, 55), 6.0f, ImDrawFlags_RoundCornersAll, 1.0f);
			ImGui::Dummy(ImVec2(prevW, prevH + 2.0f));

			ImGuiColorEditFlags flags =
				ImGuiColorEditFlags_NoSidePreview |
				ImGuiColorEditFlags_NoSmallPreview |
				ImGuiColorEditFlags_NoInputs |
				ImGuiColorEditFlags_AlphaBar |
				ImGuiColorEditFlags_PickerHueBar;

			ImGui::SetNextItemWidth(prevW);
			if (ImGui::ColorPicker4("##cora_picker", rgba, flags)) {
				changed = true;
			}

			ImGui::EndPopup();
		}

		ImGui::PopStyleVar(4);
		ImGui::PopStyleColor(7);

		return changed;
	}

	bool ColorSwatch(const char* id, const char* label, float* rgba, float x, float y, float w, float h) {
		if (!rgba) return false;

		ImDrawList* draw = ImGui::GetWindowDrawList();
		const float dt = ImGui::GetIO().DeltaTime;

		float sx = std::floor(x);
		float sy = std::floor(y);
		float sw = std::floor(w);
		float sh = std::floor(h);

		ImGui::SetCursorScreenPos(ImVec2(sx, sy));
		ImGui::InvisibleButton(id, ImVec2(sw, sh));
		bool hovered = ImGui::IsItemHovered();
		if (ImGui::IsItemClicked()) {
			ImGui::OpenPopup(id);
		}

		ImGuiID idHov = ImGui::GetID((std::string(id) + "_swh").c_str());
		float animHov = Animations::Approach(
			ImGui::GetStateStorage()->GetFloat(idHov, hovered ? 1.0f : 0.0f),
			hovered ? 1.0f : 0.0f,
			16.0f,
			dt
		);
		ImGui::GetStateStorage()->SetFloat(idHov, animHov);

		ImU32 fillCol = ImGui::ColorConvertFloat4ToU32(ImVec4(rgba[0], rgba[1], rgba[2], rgba[3]));
		ImU32 rimCol = Animations::LerpColor(IM_COL32(255, 255, 255, 44), IM_COL32(255, 255, 255, 165), animHov);

		draw->AddRectFilled(ImVec2(sx, sy), ImVec2(sx + sw, sy + sh), fillCol, 4.0f, ImDrawFlags_RoundCornersAll);
		draw->AddRect(ImVec2(sx, sy), ImVec2(sx + sw, sy + sh), rimCol, 4.0f, ImDrawFlags_RoundCornersAll, 1.0f);

		char titleBuf[64];
		snprintf(titleBuf, sizeof(titleBuf), "%s Color", label ? label : "Color");
		return ColorPickerPopup(id, titleBuf, rgba);
	}

	std::vector<CardRect> ComputeAutoLayout(
		ImVec2 areaOrigin,
		ImVec2 areaSize,
		float gap,
		const std::vector<CardSpec>& cards
	) {
		std::vector<CardRect> result(cards.size());

		float leftSumWeight = 0.0f;
		float rightSumWeight = 0.0f;
		int leftCount = 0;
		int rightCount = 0;

		for (const auto& c : cards) {
			float w = (c.weight > 0.05f) ? c.weight : 1.0f;
			if (c.column == CardColumn::Left) {
				leftSumWeight += w;
				leftCount++;
			}
			else {
				rightSumWeight += w;
				rightCount++;
			}
		}

		bool hasLeft = leftCount > 0;
		bool hasRight = rightCount > 0;

		float leftW = 0.0f;
		float rightW = 0.0f;
		if (hasLeft && hasRight) {
			float usableW = areaSize.x - gap;
			leftW = std::floor(usableW * 0.54f);
			rightW = std::floor(usableW - leftW);
		}
		else if (hasLeft) {
			leftW = std::floor(areaSize.x);
		}
		else if (hasRight) {
			rightW = std::floor(areaSize.x);
		}

		float leftAvailH = areaSize.y - gap * (float)((leftCount > 0) ? (leftCount - 1) : 0);
		float rightAvailH = areaSize.y - gap * (float)((rightCount > 0) ? (rightCount - 1) : 0);
		if (leftAvailH < 80.0f) leftAvailH = 80.0f;
		if (rightAvailH < 80.0f) rightAvailH = 80.0f;

		float curLeftY = std::floor(areaOrigin.y);
		float curRightY = std::floor(areaOrigin.y);
		float leftX = std::floor(areaOrigin.x);
		float rightX = std::floor(areaOrigin.x + (hasLeft ? (leftW + gap) : 0.0f));

		for (size_t i = 0; i < cards.size(); i++) {
			float w = (cards[i].weight > 0.05f) ? cards[i].weight : 1.0f;
			if (cards[i].column == CardColumn::Left) {
				float h = std::floor(leftAvailH * (w / (leftSumWeight > 0.0f ? leftSumWeight : 1.0f)));
				result[i] = { ImVec2(leftX, curLeftY), ImVec2(leftW, h) };
				curLeftY += h + gap;
			}
			else {
				float h = std::floor(rightAvailH * (w / (rightSumWeight > 0.0f ? rightSumWeight : 1.0f)));
				result[i] = { ImVec2(rightX, curRightY), ImVec2(rightW, h) };
				curRightY += h + gap;
			}
		}

		return result;
	}

	void BeginCard(const char* id, const char* title, ImVec2 size) {
		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
		ImGui::BeginChild(id, size, false, ImGuiWindowFlags_NoScrollbar);

		ImDrawList* draw = ImGui::GetWindowDrawList();
		ImVec2 pMin = ImGui::GetWindowPos();
		ImVec2 pMax = ImVec2(pMin.x + size.x, pMin.y + size.y);

		// Fundo + borda completa nos 4 lados sem corte
		draw->AddRectFilled(pMin, pMax, IM_COL32(18, 19, 23, 255), 10.0f, ImDrawFlags_RoundCornersAll);
		draw->AddRect(
			ImVec2(pMin.x + 0.5f, pMin.y + 0.5f),
			ImVec2(pMax.x - 0.5f, pMax.y - 0.5f),
			IM_COL32(255, 255, 255, 24),
			10.0f,
			ImDrawFlags_RoundCornersAll,
			1.0f
		);
		draw->AddLine(
			ImVec2(pMin.x + 12.0f, pMin.y + 1.0f),
			ImVec2(pMax.x - 12.0f, pMin.y + 1.0f),
			IM_COL32(255, 255, 255, 26),
			1.0f
		);

		if (title && title[0] != '\0') {
			if (Fonts::Tab) ImGui::PushFont(Fonts::Tab);
			ImVec2 titleSz = ImGui::CalcTextSize(title);
			float innerW = size.x - 36.0f;
			float titleX = std::floor(pMin.x + 18.0f + (innerW - titleSz.x) * 0.5f);
			float titleY = std::floor(pMin.y + 14.0f);

			ImGui::SetCursorScreenPos(ImVec2(titleX, titleY));
			ImGui::TextColored(ImVec4(0.96f, 0.97f, 0.99f, 1.00f), "%s", title);
			if (Fonts::Tab) ImGui::PopFont();

			float lineY = std::floor(titleY + titleSz.y + 8.0f);
			draw->AddLine(
				ImVec2(pMin.x + 18.0f, lineY),
				ImVec2(pMax.x - 18.0f, lineY),
				IM_COL32(255, 255, 255, 18),
				1.0f
			);

			ImGui::SetCursorScreenPos(ImVec2(pMin.x + 18.0f, lineY + 12.0f));
			ImGui::Dummy(ImVec2(0.0f, 0.0f));
		}
		else {
			ImGui::SetCursorScreenPos(ImVec2(pMin.x + 18.0f, pMin.y + 16.0f));
			ImGui::Dummy(ImVec2(0.0f, 0.0f));
		}
	}

	void EndCard() {
		ImGui::EndChild();
		ImGui::PopStyleVar(2);
		ImGui::PopStyleColor(1);
	}
}