#pragma once

#include "NKCanvas/App/NkCanvasGuiApp.h"
#include "NKCanvas/App/NkCanvasSplash.h"
#include "NKEvent/NkKeyboardEvent.h"

namespace nkentseu {
    class OutbreakChase : public renderer::NkCanvasGuiApp {
        public:
            OutbreakChase();
        
        protected:
            bool OnGuiInit() override;

            bool OnKeyPress(const NkKeyPressEvent &event) override;
            bool OnPointer(const NkPointer &pointer) override;

            void OnDraw(nkgui::NkGuiDrawList &dl) override;
            void OnTick(float32 deltaTime) override;
        
        private:
            void CalculateFPS(float32 deltaTime);
            void DrawFPS(nkgui::NkGuiDrawList &dl);
            
            nkgui::NkGuiFont m_font;
            renderer::NkCanvasSplash m_splash;
            float32 m_fpsElapsedTime = 0.0f;
            float32 m_fps = 0.0f;
            unsigned int m_frameCount = 0;
    };

}; // namespace nkensteu
