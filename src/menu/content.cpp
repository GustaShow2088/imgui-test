#include "content.h"
#include "fonts.h"
#include "widgets.h"
#include <vector>

namespace Content {
	// =========================================================================
	// 1. SUAS VARIÁVEIS / ESTADOS (adicione novas aqui quando quiser)
	// =========================================================================
	static bool aimEnabled = true;
	static bool silentAim = false;
	static bool rcsEnabled = false;
	static bool visCheck = true;
	static float aimFov = 95.0f;
	static float aimSmooth = 6.5f;

	static bool drawFov = true;
	static bool fovFilled = false;
	static bool targetLockLine = false;

	static bool espBox = true;
	static bool espSkeleton = false;
	static bool espHealth = true;
	static bool espNames = false;
	static float espMaxDist = 250.0f;

	static bool espItems = false;
	static bool espVehicles = false;

	static bool noRecoil = false;
	static bool fastReload = false;
	static bool autoSprint = true;

	static bool trollSpin = false;
	static bool trollFakeLag = false;
	static bool trollChatSpam = false;

	static bool streamProof = true;
	static bool vsync = true;
	static bool showWatermark = true;
	static bool autoSave = false;

	// Cores (RGBA)
	static float colBox[4] = { 0.95f, 0.96f, 0.98f, 1.00f };
	static float colSkeleton[4] = { 0.72f, 0.76f, 0.84f, 1.00f };
	static float colHealth[4] = { 0.35f, 0.85f, 0.55f, 1.00f };
	static float colNames[4] = { 0.90f, 0.92f, 0.96f, 1.00f };
	static float colItems[4] = { 0.82f, 0.85f, 0.90f, 1.00f };
	static float colVehicles[4] = { 0.68f, 0.74f, 0.84f, 1.00f };
	static float colFov[4] = { 0.85f, 0.88f, 0.94f, 1.00f };
	static float colTarget[4] = { 0.92f, 0.94f, 0.98f, 1.00f };

	// =========================================================================
	// 2. HELPERS DE LINHA (checkbox + label + swatch de cor / slider)
	// =========================================================================
	static float AddCheckbox(
		const char* id,
		const char* label,
		bool* state,
		float rowLeftX,
		float rowTopY,
		float innerWidth,
		float* colorRgba = nullptr,
		const char* swatchId = nullptr
	) {
		const float rowH = 32.0f;
		const float chkSize = 19.0f;
		const float midY = rowTopY + rowH * 0.5f;
		const float leftPadX = rowLeftX + 4.0f;

		ImGui::SetCursorScreenPos(ImVec2(leftPadX, midY - chkSize * 0.5f));
		Widgets::CheckBox(id, state, chkSize);

		if (Fonts::Tab) ImGui::PushFont(Fonts::Tab);
		ImVec2 textSize = ImGui::CalcTextSize(label);
		float textX = leftPadX + chkSize + 12.0f;
		float textY = midY - textSize.y * 0.5f;
		ImGui::SetCursorScreenPos(ImVec2(textX, textY));
		ImGui::TextColored(ImVec4(0.92f, 0.94f, 0.97f, 1.00f), "%s", label);
		if (Fonts::Tab) ImGui::PopFont();

		if (colorRgba && swatchId) {
			const float swatchW = 26.0f;
			const float swatchH = 16.0f;
			float swatchX = rowLeftX + innerWidth - swatchW - 4.0f;
			float swatchY = midY - swatchH * 0.5f;
			Widgets::ColorSwatch(swatchId, label, colorRgba, swatchX, swatchY, swatchW, swatchH);
		}

		return rowTopY + rowH + 6.0f;
	}

	static float AddSlider(
		const char* id,
		const char* label,
		float* v,
		float vMin,
		float vMax,
		float rowLeftX,
		float rowTopY,
		float innerWidth,
		const char* fmt = "%.1f"
	) {
		float startY = rowTopY + 4.0f;
		ImGui::SetCursorScreenPos(ImVec2(rowLeftX + 4.0f, startY));
		Widgets::SliderFloat(id, label, v, vMin, vMax, innerWidth - 8.0f, fmt);
		return startY + 20.0f + 8.0f + 12.0f + 10.0f;
	}

	// =========================================================================
	// 3. DEFINIÇÃO DAS ABINHAS (CARDS) POR ABA
	// =========================================================================
	static std::vector<Widgets::CardSpec> GetCards(int tab) {
		if (tab == 0) {
			return {
				{ "##c_aim_bot", "Bot",     Widgets::CardColumn::Left,  1.25f },
				{ "##c_aim_gen", "General", Widgets::CardColumn::Right, 0.95f },
				{ "##c_aim_vis", "Visual",  Widgets::CardColumn::Right, 1.05f },
			};
		}
		if (tab == 1) {
			return {
				{ "##c_vis_main", "Visual",  Widgets::CardColumn::Left,  1.35f },
				{ "##c_vis_gen",  "General", Widgets::CardColumn::Right, 0.90f },
				{ "##c_vis_misc", "Misc",    Widgets::CardColumn::Right, 1.10f },
			};
		}
		if (tab == 2) {
			return {
				{ "##c_msc_1", "Misc",    Widgets::CardColumn::Left,  1.05f },
				{ "##c_msc_2", "General", Widgets::CardColumn::Left,  0.95f },
				{ "##c_msc_3", "Bot",     Widgets::CardColumn::Right, 1.15f },
				{ "##c_msc_4", "Visual",  Widgets::CardColumn::Right, 0.85f },
			};
		}
		return {
			{ "##c_set_1", "System",  Widgets::CardColumn::Left,  1.15f },
			{ "##c_set_2", "General", Widgets::CardColumn::Left,  0.85f },
			{ "##c_set_3", "Visual",  Widgets::CardColumn::Right, 1.00f },
			{ "##c_set_4", "Misc",    Widgets::CardColumn::Right, 1.00f },
		};
	}

	// =========================================================================
	// 4. CONTEÚDO DE CADA ABINHA
	// =========================================================================
	static void RenderCardItems(int tab, int cardIndex, ImVec2 cardPos, float cardWidth) {
		const float rowLeftX = cardPos.x + 18.0f;
		const float innerW = cardWidth - 36.0f;

		if (Fonts::Tab) ImGui::PushFont(Fonts::Tab);
		float titleH = ImGui::CalcTextSize("A").y;
		if (Fonts::Tab) ImGui::PopFont();
		float y = cardPos.y + 14.0f + titleH + 8.0f + 12.0f;

		if (tab == 0) {
			if (cardIndex == 0) {
				y = AddCheckbox("##aim_en", "Aim Assist", &aimEnabled, rowLeftX, y, innerW);
				y = AddCheckbox("##aim_sl", "Silent Aim", &silentAim, rowLeftX, y, innerW);
				y = AddCheckbox("##aim_rcs", "Recoil Control", &rcsEnabled, rowLeftX, y, innerW);
				y = AddSlider("##aim_sm", "Smoothness", &aimSmooth, 1.0f, 20.0f, rowLeftX, y, innerW, "%.1f");
			}
			else if (cardIndex == 1) {
				y = AddCheckbox("##aim_vis", "Visibility Check", &visCheck, rowLeftX, y, innerW);
				y = AddSlider("##aim_fv", "FOV Radius", &aimFov, 15.0f, 360.0f, rowLeftX, y, innerW, "%.0fpx");
			}
			else {
				y = AddCheckbox("##aim_fov", "Draw FOV Circle", &drawFov, rowLeftX, y, innerW, colFov, "##sw_aim_fov");
				y = AddCheckbox("##aim_fil", "Filled FOV", &fovFilled, rowLeftX, y, innerW);
				y = AddCheckbox("##aim_ln", "Target Line", &targetLockLine, rowLeftX, y, innerW, colTarget, "##sw_aim_ln");
			}
		}
		else if (tab == 1) {
			if (cardIndex == 0) {
				y = AddCheckbox("##esp_box", "2D Bounding Box", &espBox, rowLeftX, y, innerW, colBox, "##sw_box");
				y = AddCheckbox("##esp_skel", "Skeleton ESP", &espSkeleton, rowLeftX, y, innerW, colSkeleton, "##sw_skel");
				y = AddCheckbox("##esp_hp", "Health Bar", &espHealth, rowLeftX, y, innerW, colHealth, "##sw_hp");
				y = AddCheckbox("##esp_nm", "Player Names", &espNames, rowLeftX, y, innerW, colNames, "##sw_nm");
				y = AddSlider("##esp_dst", "Max Distance", &espMaxDist, 50.0f, 1000.0f, rowLeftX, y, innerW, "%.0fm");
			}
			else if (cardIndex == 1) {
				y = AddCheckbox("##vis_itm", "Item ESP", &espItems, rowLeftX, y, innerW, colItems, "##sw_itm");
				y = AddCheckbox("##vis_veh", "Vehicle ESP", &espVehicles, rowLeftX, y, innerW, colVehicles, "##sw_veh");
			}
			else {
				y = AddCheckbox("##vis_fov", "FOV Ring", &drawFov, rowLeftX, y, innerW, colFov, "##sw_vis_fov");
				y = AddCheckbox("##vis_fil", "Filled FOV", &fovFilled, rowLeftX, y, innerW);
			}
		}
		else if (tab == 2) {
			if (cardIndex == 0) {
				y = AddCheckbox("##msc_rec", "No Recoil", &noRecoil, rowLeftX, y, innerW);
				y = AddCheckbox("##msc_rld", "Fast Reload", &fastReload, rowLeftX, y, innerW);
				y = AddCheckbox("##msc_spr", "Auto Sprint", &autoSprint, rowLeftX, y, innerW);
			}
			else if (cardIndex == 1) {
				y = AddCheckbox("##trl_spn", "Spin Bot", &trollSpin, rowLeftX, y, innerW);
				y = AddCheckbox("##trl_lag", "Fake Lag", &trollFakeLag, rowLeftX, y, innerW);
				y = AddCheckbox("##trl_spm", "Chat Spam", &trollChatSpam, rowLeftX, y, innerW);
			}
			else if (cardIndex == 2) {
				y = AddCheckbox("##msc_aim", "Aim Assist", &aimEnabled, rowLeftX, y, innerW);
				y = AddCheckbox("##msc_sl", "Silent Aim", &silentAim, rowLeftX, y, innerW);
			}
			else {
				y = AddCheckbox("##msc_wmk", "Watermark", &showWatermark, rowLeftX, y, innerW);
			}
		}
		else {
			if (cardIndex == 0) {
				y = AddCheckbox("##set_str", "Stream Proof", &streamProof, rowLeftX, y, innerW);
				y = AddCheckbox("##set_vsy", "VSync Overlay", &vsync, rowLeftX, y, innerW);
				y = AddCheckbox("##set_sav", "Auto Load", &autoSave, rowLeftX, y, innerW);
			}
			else if (cardIndex == 1) {
				y = AddCheckbox("##set_wmk", "Watermark", &showWatermark, rowLeftX, y, innerW);
			}
			else if (cardIndex == 2) {
				y = AddCheckbox("##set_fov", "FOV Ring", &drawFov, rowLeftX, y, innerW, colFov, "##sw_set_fov");
			}
			else {
				y = AddCheckbox("##set_spr", "Auto Sprint", &autoSprint, rowLeftX, y, innerW);
				y = AddCheckbox("##set_rec", "No Recoil", &noRecoil, rowLeftX, y, innerW);
			}
		}
		(void)y;
	}

	void RenderTab(int tab, ImVec2 areaOrigin, ImVec2 areaSize, ImVec2 childScreenOrigin) {
		const float gap = 14.0f;
		std::vector<Widgets::CardSpec> cards = GetCards(tab);
		std::vector<Widgets::CardRect> rects = Widgets::ComputeAutoLayout(areaOrigin, areaSize, gap, cards);

		for (size_t i = 0; i < cards.size(); i++) {
			ImGui::SetCursorPos(rects[i].pos);
			Widgets::BeginCard(cards[i].id, cards[i].title, rects[i].size);
			ImVec2 cardScreenPos(childScreenOrigin.x + rects[i].pos.x, childScreenOrigin.y + rects[i].pos.y);
			RenderCardItems(tab, (int)i, cardScreenPos, rects[i].size.x);
			Widgets::EndCard();
		}
	}
}