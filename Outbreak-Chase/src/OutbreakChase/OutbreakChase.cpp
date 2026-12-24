#include "OutbreakChase.h"

namespace nkentseu {

    OutbreakChase::OutbreakChase() {
        Config().title = "Outbreak Chase";
        Config().width = 1360;
        Config().height = 720;
        Config().clearColor = renderer::NkColor2D::Black;
    }

    void OutbreakChase::OnDraw(nkgui::NkGuiDrawList &dl) {

    }

    void OutbreakChase::OnTick(float32 deltaTime) {
        
    }

}; // namespace nkensteu
