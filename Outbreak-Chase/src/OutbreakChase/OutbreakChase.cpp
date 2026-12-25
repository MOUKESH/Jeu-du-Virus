#include "OutbreakChase.h"

#include <cmath>
#include <string>

namespace nkentseu {
    
    OutbreakChase::OutbreakChase() {
        Config().title = "Outbreak Chase";
        Config().width = 1360;
        Config().height = 720;
        Config().clearColor = renderer::NkColor2D::Black;
    }

    bool OutbreakChase::OnGuiInit() {
        m_font.texId = 0x4F424331u;
        bool init = m_font.LoadFromFile("Outbreak-Chase/assets/fonts/Space_Mono/SpaceMono-Bold.ttf", 24);
        
        if(!init || !TeleverserPolice(m_font)) {
            return false;
        }

        return true;
    }

    void OutbreakChase::OnDraw(nkgui::NkGuiDrawList &dl) {
        DrawFPS(dl);
    }

    void OutbreakChase::OnTick(float32 deltaTime) {
        CalculateFPS(deltaTime);
    }

    bool OutbreakChase::OnKeyPress(const NkKeyPressEvent &event) {
        if (event.GetKey() == NkKey::NK_ESCAPE) {
            Quit();
            return true;
        }

        return false;
    }

    bool OutbreakChase::OnPointer(const NkPointer &pointer) {
        return false;
    }

    // == FPS Logic ==============================================
    void OutbreakChase::CalculateFPS(float32 deltaTime) {
        if (!std::isfinite(deltaTime) || deltaTime <= 0.0f) {
            return;
        }

        m_fpsElapsedTime += deltaTime;
        ++m_frameCount;

        if (m_fpsElapsedTime >= 1.0f) {
            m_fps = static_cast<float32>(m_frameCount) / m_fpsElapsedTime;
            m_fpsElapsedTime = 0.0f;
            m_frameCount = 0;
        }
    }

    void OutbreakChase::DrawFPS(nkgui::NkGuiDrawList &dl) {
        const nkgui::NkVec2 pos = {
            static_cast<float32>(Config().width) - 100.f,
            30.f
        };
        const std::string fpsText = "FPS: " + std::to_string(static_cast<unsigned int>(m_fps + 0.5f));
        Text(dl, &m_font, pos.x, pos.y, fpsText.c_str(), nkgui::NkColor::White);
    }

}; // namespace nkensteu
