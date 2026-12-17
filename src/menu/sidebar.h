#pragma once

namespace Sidebar {
	void Render(int& selectedTab, float width, float height);
	void SetConnected(bool connected);
	bool IsConnected();
}