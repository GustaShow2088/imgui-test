#pragma once
#include "imgui.h"
#include <vector>

namespace Widgets {
	enum class CardColumn {
		Left,
		Right
	};

	struct CardSpec {
		const char* id;
		const char* title;
		CardColumn column;
		float weight;
	};

	struct CardRect {
		ImVec2 pos;
		ImVec2 size;
	};

	// Checkbox arredondado, sem borda/stroke, com check branco (✓) animado
	bool CheckBox(const char* id, bool* v, float size = 19.0f);

	// Slider com profundidade (trilho afundado + knob com aro e textura)
	bool SliderFloat(const char* id, const char* label, float* v, float vMin, float vMax, float width, const char* fmt = "%.1f");

	// Swatch de cor com popup personalizado no tema escuro monocromático do menu
	bool ColorPickerPopup(const char* popupId, const char* title, float* rgba);
	bool ColorSwatch(const char* id, const char* label, float* rgba, float x, float y, float w = 26.0f, float h = 16.0f);

	// Calcula automaticamente os retângulos dos cards nas colunas Left e Right
	std::vector<CardRect> ComputeAutoLayout(
		ImVec2 areaOrigin,
		ImVec2 areaSize,
		float gap,
		const std::vector<CardSpec>& cards
	);

	// Card monocromático com padding interno e título centralizado
	void BeginCard(const char* id, const char* title, ImVec2 size);
	void EndCard();
}