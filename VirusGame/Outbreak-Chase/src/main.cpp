#include "NKWindow/NKWindow.h"
#include "NKWindow/NKMain.h"
#include "NKCanvas/App/NkCanvasGuiApp.h"

NKENTSEU_DEFINE_APP_DATA(([]() {
    nkentseu::NkAppData data{};
    data.appName = "Outbreak Chase";
    data.appVersion = "0.1.0";
    return data;
})());

class OutbreakChase : public nkentseu::renderer::NkCanvasGuiApp {
public:
    OutbreakChase() {
        Config().title = "Outbreak Chase";
        Config().width = 1360;
        Config().height = 720;
        Config().clearColor = nkentseu::renderer::NkColor2D::Black;
    }

};

int nkmain(const nkentseu::NkEntryState& state) {
    return nkentseu::renderer::NkCanvasApp::Run<OutbreakChase>(state);
}
