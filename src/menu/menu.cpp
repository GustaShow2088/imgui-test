#include "menu.h"
#include "content.h"
#include "fonts.h"
#include "sidebar.h"
#include "imgui.h"
#include <cmath>

namespace Menu {
	static int selectedTab = 0;
	static bool dragging = false;
	static POINT dragStartMouse{};
	static RECT dragStartWin{};

	static void HandleWindowDrag(HWND hwnd) {
		if (ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !ImGui::IsAnyItemHovered() && ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows)) {
			dragging = true;
			GetCursorPos(&dragStartMouse);
			GetWindowRect(hwnd, &dragStartWin);
		}

		if (dragging) {
			if (ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
				POINT curMouse{};
				GetCursorPos(&curMouse);
				int newX = dragStartWin.left + (curMouse.x - dragStartMouse.x);
				int newY = dragStartWin.top + (curMouse.y - dragStartMouse.y);
				SetWindowPos(hwnd, nullptr, newX, newY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
			}
			else {
				dragging = false;
			}
		}
	}

	static void RenderContentPanel(float width, float height) {
		const float padX = 22.0f;
		const float padTop = 28.0f;

		ImGui::SetCursorPos(ImVec2(205.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::BeginChild("##ContentArea", ImVec2(width, height), false, ImGuiWindowFlags_NoScrollbar);

		const char* tabNames[] = { "Aimbot", "Visuals", "Misc", "Settings" };
		const char* currentName = (selectedTab >= 0 && selectedTab < 4) ? tabNames[selectedTab] : "Aimbot";

		ImGui::SetCursorPos(ImVec2(padX, padTop));
		if (Fonts::Title) ImGui::PushFont(Fonts::Title);
		ImGui::TextColored(ImVec4(0.97f, 0.98f, 1.00f, 1.00f), "%s", currentName);
		if (Fonts::Title) ImGui::PopFont();

		float gridTopY = std::floor(ImGui::GetCursorPosY() + 14.0f);
		float gridH = std::floor(height - gridTopY - 22.0f);
		if (gridH < 140.0f) gridH = 140.0f;

		ImVec2 childScreenOrigin = ImGui::GetWindowPos();
		Content::RenderTab(
			selectedTab,
			ImVec2(padX, gridTopY),
			ImVec2(std::floor(width - padX * 2.0f), gridH),
			childScreenOrigin
		);

		ImGui::EndChild();
		ImGui::PopStyleVar(1);
		ImGui::PopStyleColor(1);
	}

	void RenderMenu(HWND hwnd) {
		if (Fonts::Regular) {
			ImGui::PushFont(Fonts::Regular);
		}

		const float menuRounding = 12.0f;

		ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
		ImGui::SetNextWindowSize(ImVec2(800.0f, 600.0f));

		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, menuRounding);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);

		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.045f, 0.045f, 0.052f, 1.00f));

		ImGuiWindowFlags flags =
			ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove |
			ImGuiWindowFlags_NoCollapse |
			ImGuiWindowFlags_NoBringToFrontOnFocus;

		ImGui::Begin("##Menu", nullptr, flags);

		Sidebar::Render(selectedTab, 205.0f, 600.0f);
		RenderContentPanel(800.0f - 205.0f, 600.0f);

		ImDrawList* draw = ImGui::GetWindowDrawList();
		ImVec2 winPos = ImGui::GetWindowPos();
		draw->AddLine(
			ImVec2(winPos.x + 205.0f, winPos.y + 10.0f),
			ImVec2(winPos.x + 205.0f, winPos.y + 590.0f),
			IM_COL32(60, 60, 68, 140),
			1.0f
		);

		ImDrawList* fg = ImGui::GetForegroundDrawList();
		fg->AddRect(
			ImVec2(winPos.x + 0.5f, winPos.y + 0.5f),
			ImVec2(winPos.x + 800.0f - 0.5f, winPos.y + 600.0f - 0.5f),
			IM_COL32(110, 114, 126, 175),
			menuRounding,
			ImDrawFlags_RoundCornersAll,
			1.0f
		);

		HandleWindowDrag(hwnd);

		ImGui::End();

		ImGui::PopStyleColor();
		ImGui::PopStyleVar(5);

		if (Fonts::Regular) {
			ImGui::PopFont();
		}
	}
}