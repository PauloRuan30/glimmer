#pragma once

#include "Sidebar.hpp"
#include "LogPanel.hpp"

namespace Glimmer::GUI {

class GuiManager {
public:
    GuiManager();
    void InitializeTheme();
    void RenderLayout(float screen_width, float screen_height);

    Sidebar& GetSidebar() { return m_sidebar; }
    LogPanel& GetLogPanel() { return m_log_panel; }

private:
    Sidebar m_sidebar;
    LogPanel m_log_panel;
};

} // namespace Glimmer::GUI