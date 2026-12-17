#pragma once
#include "imgui.h"

namespace Content {
	// Renderiza todo o conteúdo da aba selecionada (0 = Aimbot, 1 = Visuals, 2 = Misc, 3 = Settings)
	void RenderTab(int tab, ImVec2 areaOrigin, ImVec2 areaSize, ImVec2 childScreenOrigin);
}