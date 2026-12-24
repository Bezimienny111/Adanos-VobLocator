#include "VobLocator.h"

namespace adanos {
extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=LocatorTab,.draw=[](Frame& frame){frame.hud.drawLocator(frame);}};
    return &api;
}
} // namespace adanos
