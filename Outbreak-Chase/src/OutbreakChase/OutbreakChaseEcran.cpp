#include <string>
#include "OutbreakChaseEcran.h"
#include "NKCanvas/App/NkCanvasTexte.h"

namespace nkentseu {

    void DrawFPS(nkgui::NkGuiDrawList &dl, NkGuiFont* font, const renderer::NkLayoutInfo& info, float32 fps) {
        const nkgui::NkVec2 pos = {
            static_cast<float32>(info.width) - 100.f,
            30.f
        };
        const std::string fpsText = "FPS: " + std::to_string(static_cast<unsigned int>(fps + 0.5f));
        renderer::NkTexte(dl, font, pos.x, pos.y, fpsText.c_str(), nkgui::NkColor::White);
    }

}; // namespace nkentseu
