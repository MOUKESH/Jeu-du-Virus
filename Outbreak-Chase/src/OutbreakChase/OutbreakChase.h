#pragma once

#include "NKCanvas/App/NkCanvasGuiApp.h"

namespace nkentseu {
    class OutbreakChase : public renderer::NkCanvasGuiApp {
    public:
        OutbreakChase();
    
    protected:
        void OnDraw(nkgui::NkGuiDrawList &dl) override;
        void OnTick(float32 deltaTime) override;
    
    private:
    };

}; // namespace nkensteu
