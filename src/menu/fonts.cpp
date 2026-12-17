#include "fonts.h"

namespace Fonts {
	ImFont* Title = nullptr;
	ImFont* Subtitle = nullptr;
	ImFont* Tab = nullptr;
	ImFont* Regular = nullptr;

	static ImFont* TryLoadFont(ImFontAtlas* atlas, const char* path, float size, int oversample) {
		ImFontConfig cfg;
		cfg.Flags = ImFontFlags_NoLoadError;
		cfg.OversampleH = oversample;
		cfg.OversampleV = oversample;
		cfg.PixelSnapH = (size <= 15.0f);
		return atlas->AddFontFromFileTTF(path, size, &cfg);
	}

	void Load() {
		ImGuiIO& io = ImGui::GetIO();

		// Tenta fontes bold reais do Windows com oversampling alto para evitar serrilhado
		const char* boldCandidates[] = {
			"C:\\Windows\\Fonts\\segoeb.ttf",
			"C:\\Windows\\Fonts\\arialbd.ttf",
			"C:\\Windows\\Fonts\\calibrib.ttf"
		};
		const char* semiCandidates[] = {
			"C:\\Windows\\Fonts\\seguisb.ttf",
			"C:\\Windows\\Fonts\\segoeui.ttf",
			"C:\\Windows\\Fonts\\arial.ttf"
		};
		const char* regularCandidates[] = {
			"C:\\Windows\\Fonts\\segoeui.ttf",
			"C:\\Windows\\Fonts\\arial.ttf"
		};

		for (const char* p : regularCandidates) {
			Regular = TryLoadFont(io.Fonts, p, 16.0f, 3);
			if (Regular) break;
		}
		if (!Regular) Regular = io.Fonts->AddFontDefault();

		for (const char* p : boldCandidates) {
			Title = TryLoadFont(io.Fonts, p, 28.0f, 3);
			if (Title) break;
		}
		if (!Title) Title = Regular;

		Subtitle = TryLoadFont(io.Fonts, "C:\\Windows\\Fonts\\segoeui.ttf", 12.5f, 3);
		if (!Subtitle) Subtitle = Regular;

		for (const char* p : semiCandidates) {
			Tab = TryLoadFont(io.Fonts, p, 17.0f, 3);
			if (Tab) break;
		}
		if (!Tab) Tab = Regular;
	}
}