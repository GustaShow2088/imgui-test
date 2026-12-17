#include "sidebar.h"
#include "animations.h"
#include "fonts.h"
#include "icons.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <cstdio>

namespace Sidebar {
	static constexpr const char* kTitleText = "devcora";
	static constexpr const char* kSubtitleText = "v1.0 • external";
	static constexpr float kTopPadding = 44.0f;
	static constexpr float kBottomPadding = 18.0f;
	static constexpr float kSidePadding = 16.0f;
	static constexpr float kMenuRounding = 12.0f;
	static constexpr float kTabHeight = 40.0f;
	static constexpr float kTabRounding = 8.0f;
	static constexpr float kIconSize = 20.0f;
	static constexpr float kIconStroke = 2.0f;
	static constexpr float kIconTextGap = 12.0f;
	static constexpr float kLetterSpacing = 0.6f;

	// Status automático (controlado pela detecção do jogo via SetConnected)
	static bool s_connected = false;

	void SetConnected(bool connected) {
		s_connected = connected;
	}

	bool IsConnected() {
		return s_connected;
	}

	static void DrawTabIcon(ImDrawList* draw, int index, ImVec2 center, ImU32 color) {
		if (index == 0)      Icons::DrawAimbot(draw, center, kIconSize, color, kIconStroke);
		else if (index == 1) Icons::DrawEye(draw, center, kIconSize, color, kIconStroke);
		else if (index == 2) Icons::DrawMisc(draw, center, kIconSize, color, kIconStroke);
		else if (index == 3) Icons::DrawSettings(draw, center, kIconSize, color, kIconStroke);
	}

	static float CalcSpacedTextWidth(const char* text, float spacing) {
		float w = 0.0f;
		int len = 0;
		for (const char* p = text; *p; ++p) {
			w += ImGui::CalcTextSize(p, p + 1).x;
			len++;
		}
		if (len > 1) w += spacing * (float)(len - 1);
		return w;
	}

	static void DrawSpacedText(ImDrawList* draw, ImVec2 pos, ImU32 color, const char* text, float spacing) {
		float x = pos.x;
		for (const char* p = text; *p; ++p) {
			char buf[2] = { *p, '\0' };
			draw->AddText(ImVec2(x, pos.y), color, buf);
			x += ImGui::CalcTextSize(buf).x + spacing;
		}
	}

	static bool TabItem(
		const char* id,
		const char* label,
		int index,
		bool active,
		ImDrawList* draw,
		float availWidth,
		float iconColStartX,
		float dt
	) {
		static float activeAnim[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
		static float hoverAnim[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

		ImVec2 rectMin = ImGui::GetCursorScreenPos();
		ImRect rect(rectMin, ImVec2(rectMin.x + availWidth, rectMin.y + kTabHeight));

		ImGui::InvisibleButton(id, ImVec2(availWidth, kTabHeight));
		bool hovered = ImGui::IsItemHovered();
		bool clicked = ImGui::IsItemClicked();

		activeAnim[index] = Animations::Approach(activeAnim[index], active ? 1.0f : 0.0f, 14.0f, dt);
		hoverAnim[index] = Animations::Approach(hoverAnim[index], (!active && hovered) ? 1.0f : 0.0f, 16.0f, dt);

		ImU32 idleBg = IM_COL32(0, 0, 0, 0);
		ImU32 hoverBg = IM_COL32(255, 255, 255, 13);
		ImU32 activeBg = IM_COL32(38, 41, 49, 255);

		ImU32 idleBorder = IM_COL32(0, 0, 0, 0);
		ImU32 activeBorder = IM_COL32(255, 255, 255, 28);

		ImU32 idleFg = IM_COL32(148, 155, 168, 255);
		ImU32 hoverFg = IM_COL32(215, 220, 230, 255);
		ImU32 activeFg = IM_COL32(248, 250, 252, 255);

		ImU32 bgCol = Animations::LerpColor(idleBg, hoverBg, hoverAnim[index]);
		bgCol = Animations::LerpColor(bgCol, activeBg, activeAnim[index]);

		ImU32 borderCol = Animations::LerpColor(idleBorder, activeBorder, activeAnim[index]);

		ImU32 fgCol = Animations::LerpColor(idleFg, hoverFg, hoverAnim[index]);
		fgCol = Animations::LerpColor(fgCol, activeFg, activeAnim[index]);

		if (((bgCol >> IM_COL32_A_SHIFT) & 0xFF) > 0) {
			draw->AddRectFilled(rect.Min, rect.Max, bgCol, kTabRounding, ImDrawFlags_RoundCornersAll);
		}
		if (((borderCol >> IM_COL32_A_SHIFT) & 0xFF) > 0) {
			draw->AddRect(rect.Min, rect.Max, borderCol, kTabRounding, ImDrawFlags_RoundCornersAll, 1.0f);
		}

		float centerY = rect.Min.y + kTabHeight * 0.5f;
		DrawTabIcon(draw, index, ImVec2(iconColStartX + kIconSize * 0.5f, centerY), fgCol);

		if (Fonts::Tab) ImGui::PushFont(Fonts::Tab);
		ImVec2 textSize = ImGui::CalcTextSize(label);
		float textX = iconColStartX + kIconSize + kIconTextGap;
		float textY = rect.Min.y + (kTabHeight - textSize.y) * 0.5f;
		DrawSpacedText(draw, ImVec2(textX, textY), fgCol, label, kLetterSpacing);
		if (Fonts::Tab) ImGui::PopFont();

		return clicked;
	}

	void Render(int& selectedTab, float width, float height) {
		const float availWidth = width - (kSidePadding * 2.0f);
		const float dt = ImGui::GetIO().DeltaTime;

		ImGui::SetCursorPos(ImVec2(0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(kSidePadding, kTopPadding));
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 8.0f));

		ImGui::BeginChild("##Sidebar", ImVec2(width, height), false, ImGuiWindowFlags_NoScrollbar);

		ImDrawList* draw = ImGui::GetWindowDrawList();
		ImVec2 sbMin = ImGui::GetWindowPos();
		ImVec2 sbMax = ImVec2(sbMin.x + width, sbMin.y + height);

		draw->AddRectFilled(sbMin, sbMax, IM_COL32(15, 16, 19, 255), kMenuRounding, ImDrawFlags_RoundCornersLeft);

		float childLeft = sbMin.x + kSidePadding;

		ImGui::SetCursorPosY(kTopPadding);

		if (Fonts::Title) ImGui::PushFont(Fonts::Title);
		ImVec2 titleSize = ImGui::CalcTextSize(kTitleText);
		ImGui::SetCursorPosX(kSidePadding + (availWidth - titleSize.x) * 0.5f);
		ImGui::TextColored(ImVec4(0.98f, 0.99f, 1.00f, 1.00f), "%s", kTitleText);
		if (Fonts::Title) ImGui::PopFont();

		if (Fonts::Subtitle) ImGui::PushFont(Fonts::Subtitle);
		ImVec2 subSize = ImGui::CalcTextSize(kSubtitleText);
		ImGui::SetCursorPosX(kSidePadding + (availWidth - subSize.x) * 0.5f);
		ImGui::TextColored(ImVec4(0.56f, 0.60f, 0.67f, 1.00f), "%s", kSubtitleText);
		if (Fonts::Subtitle) ImGui::PopFont();

		ImGui::Dummy(ImVec2(0.0f, 14.0f));
		ImVec2 sepTop = ImGui::GetCursorScreenPos();
		draw->AddLine(
			ImVec2(sepTop.x + 6.0f, sepTop.y),
			ImVec2(sepTop.x + availWidth - 6.0f, sepTop.y),
			IM_COL32(255, 255, 255, 16),
			1.0f
		);
		ImGui::Dummy(ImVec2(0.0f, 12.0f));

		const char* mainTabs[] = { "Aimbot", "Visuals", "Misc" };
		const char* allLabels[] = { "Aimbot", "Visuals", "Misc", "Settings" };
		float maxTextWidth = 0.0f;
		if (Fonts::Tab) ImGui::PushFont(Fonts::Tab);
		for (int i = 0; i < 4; i++) {
			float w = CalcSpacedTextWidth(allLabels[i], kLetterSpacing);
			if (w > maxTextWidth) maxTextWidth = w;
		}
		if (Fonts::Tab) ImGui::PopFont();

		float groupWidth = kIconSize + kIconTextGap + maxTextWidth;
		float iconColStartX = childLeft + (availWidth - groupWidth) * 0.5f;

		for (int i = 0; i < 3; i++) {
			ImGui::SetCursorPosX(kSidePadding);
			char idBuf[32];
			snprintf(idBuf, sizeof(idBuf), "##tab_%d", i);
			if (TabItem(idBuf, mainTabs[i], i, selectedTab == i, draw, availWidth, iconColStartX, dt)) {
				selectedTab = i;
			}
		}

		const float statusBarHeight = 30.0f;
		const float maxBottomY = height - kBottomPadding - statusBarHeight - 12.0f - kTabHeight;
		const float targetBottomY = (maxBottomY > ImGui::GetCursorPosY() + 10.0f) ? maxBottomY : (ImGui::GetCursorPosY() + 16.0f);

		ImGui::SetCursorPos(ImVec2(kSidePadding, targetBottomY));
		ImGui::Dummy(ImVec2(0.0f, 0.0f));

		ImVec2 sepBottom = ImGui::GetCursorScreenPos();
		draw->AddLine(
			ImVec2(sepBottom.x + 6.0f, sepBottom.y - 6.0f),
			ImVec2(sepBottom.x + availWidth - 6.0f, sepBottom.y - 6.0f),
			IM_COL32(255, 255, 255, 16),
			1.0f
		);

		ImGui::SetCursorPosX(kSidePadding);
		if (TabItem("##tab_3", "Settings", 3, selectedTab == 3, draw, availWidth, iconColStartX, dt)) {
			selectedTab = 3;
		}

		// Indicador de status passivo e centralizado (atualiza automaticamente quando o jogo abrir)
		float statusY = sbMax.y - kBottomPadding - statusBarHeight;
		ImRect statusRect(ImVec2(childLeft, statusY), ImVec2(childLeft + availWidth, statusY + statusBarHeight));

		draw->AddRectFilled(statusRect.Min, statusRect.Max, IM_COL32(22, 24, 29, 255), 6.0f, ImDrawFlags_RoundCornersAll);
		draw->AddRect(statusRect.Min, statusRect.Max, IM_COL32(255, 255, 255, 16), 6.0f, ImDrawFlags_RoundCornersAll, 1.0f);

		const char* statusLabel = s_connected ? "Connected" : "Disconnected";
		if (Fonts::Subtitle) ImGui::PushFont(Fonts::Subtitle);
		ImVec2 stSize = ImGui::CalcTextSize(statusLabel);
		float dotR = 3.5f;
		float gapDotText = 7.0f;
		float totalContentW = dotR * 2.0f + gapDotText + stSize.x;

		float groupStartX = statusRect.Min.x + (availWidth - totalContentW) * 0.5f;
		float midY = statusRect.Min.y + statusBarHeight * 0.5f;

		ImU32 dotCol = s_connected ? IM_COL32(34, 197, 94, 255) : IM_COL32(239, 68, 68, 255);
		draw->AddCircleFilled(ImVec2(groupStartX + dotR, midY), dotR, dotCol, 16);
		draw->AddText(
			ImVec2(groupStartX + dotR * 2.0f + gapDotText, midY - stSize.y * 0.5f),
			s_connected ? IM_COL32(226, 232, 240, 255) : IM_COL32(170, 176, 188, 255),
			statusLabel
		);
		if (Fonts::Subtitle) ImGui::PopFont();

		ImGui::SetCursorPos(ImVec2(kSidePadding, height - 2.0f));
		ImGui::Dummy(ImVec2(1.0f, 1.0f));

		ImGui::EndChild();

		ImGui::PopStyleVar(2);
		ImGui::PopStyleColor();
	}
}