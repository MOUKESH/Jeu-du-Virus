#include "NKWindow/NKWindow.h"
#include "NKWindow/NKMain.h"

#include "OutbreakChase/OutbreakChase.h"

NKENTSEU_DEFINE_APP_DATA(([]() {
    nkentseu::NkAppData data{};
    data.appName = "Outbreak Chase";
    data.appVersion = "0.1.0";
    return data;
})());

int nkmain(const nkentseu::NkEntryState& state) {
    return nkentseu::renderer::NkCanvasApp::Run<nkentseu::OutbreakChase>(state);
}
