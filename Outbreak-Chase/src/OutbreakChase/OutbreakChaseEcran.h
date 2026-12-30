// Ce fichier calcule ou vont les choses et il les dessin. Il ne decide rien 
// et donc n'affecte pas l'état du jeu

#pragma once

#include "NKCanvas/App/NkCanvasApp.h"
#include "NKGui/Core/NkGuiContext.h"
#include "NKGui/Core/NkGuiFont.h"

namespace nkentseu {
    using nkgui::NkGuiDrawList;
    using nkgui::NkGuiFont;


    void DrawBackground(NkGuiDrawList &dl, const renderer::NkLayoutInfo &info);
    void DrawMenu(NkGuiDrawList &dl, NkGuiFont *font, const renderer::NkLayoutInfo &info);
    void DrawFPS(NkGuiDrawList &dl, NkGuiFont *font, const renderer::NkLayoutInfo &info, float32 fps);

} // namespace nkentseu
