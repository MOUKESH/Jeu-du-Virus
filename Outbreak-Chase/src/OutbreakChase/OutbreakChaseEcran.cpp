#include <string>
#include "OutbreakChaseEcran.h"
#include "NKCanvas/App/NkCanvasTexte.h"

namespace nkentseu {

    void DrawBackground(nkgui::NkGuiDrawList &dl, const renderer::NkLayoutInfo &info) {
        dl.AddRectFilled(nkgui::NkRect{ 
            0.f, 0.f, 
            static_cast<float32>(info.width), 
            static_cast<float32>(info.height) }, 
            nkgui::NkColor::Turquoise);
    }

    void DrawMenu(nkgui::NkGuiDrawList &dl, NkGuiFont *font, const renderer::NkLayoutInfo &info) {
        float32 boxWidth = 240.f;
        float32 boxHeight = 64.f;

        const nkgui::NkRect box{
            (static_cast<float32>(info.width) - boxWidth) * 0.5f,
            (static_cast<float32>(info.height) - boxHeight) * 0.5f,
            boxWidth,
            boxHeight
        };

        const nkgui::NkRect box2{
            box.x,
            box.y + 100.f,
            boxWidth,
            boxHeight
        };
        
        dl.AddRectFilled(box, nkgui::NkColor{45, 70, 105, 255}, 8.f);
        renderer::NkTexteDansBoite(dl, font, box, "Play", nkgui::NkColor::White);

        dl.AddRectFilled(box2, nkgui::NkColor{45, 70, 105, 255}, 8.f);
        renderer::NkTexteDansBoite(dl, font, box2, "Settings", nkgui::NkColor::White);
    }

    void DrawFPS(nkgui::NkGuiDrawList &dl, NkGuiFont *font, const renderer::NkLayoutInfo &info, float32 fps) {
        const nkgui::NkVec2 pos = {
            static_cast<float32>(info.width) - 100.f,
            30.f
        };
        const std::string fpsText = "FPS: " + std::to_string(static_cast<unsigned int>(fps + 0.5f));
        renderer::NkTexte(dl, font, pos.x, pos.y, fpsText.c_str(), nkgui::NkColor::White);
    }

}; // namespace nkentseu
