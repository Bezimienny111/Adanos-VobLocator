// SPDX-License-Identifier: MPL-2.0
#include "VobLocator.h"

namespace adanos {
extern "C" __declspec(dllexport) unsigned* GetAdanosFrameStyleV1() {
    return &locatorFrameStyle;
}
extern "C" __declspec(dllexport) void DrawAdanosLocatorV2(Frame& frame) {
    frame.hud.drawLocator(frame,true);
}
extern "C" __declspec(dllexport) const PluginV1* GetAdanosPluginV1() {
    static const PluginV1 api{.tab=LocatorTab,.draw=[](Frame& frame){frame.hud.drawLocator(frame);}};
    return &api;
}
} // namespace adanos
