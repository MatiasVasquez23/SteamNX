#include "compat.hpp"
namespace steamnx {
Result evaluate(const Game& g, const Device& d) {
 Result r; r.route = "none";
 if (g.ram_mb > d.ram_mb) r.blockers.push_back("Game RAM requirement exceeds device RAM");
 if (g.anti_cheat) r.blockers.push_back("Anti-cheat compatibility not established");
 if (g.drm) r.blockers.push_back("DRM and Steam entitlement path not validated");
 if (g.platform == Platform::NativeArm) {
   r.route="native-arm64";
   if (!d.native_arm) r.blockers.push_back("Native ARM64 launcher unavailable");
 } else if (g.platform == Platform::Linux) {
   r.route="linux-translation";
   if (!d.linux_runtime) r.blockers.push_back("Linux runtime unavailable");
   if (g.x64 && !d.box64) r.blockers.push_back("x86-64 translator unavailable");
 } else {
   r.route="wine-box64";
   if (!d.linux_runtime) r.blockers.push_back("Linux ABI layer unavailable");
   if (!d.wine) r.blockers.push_back("Wine runtime unavailable");
   if (g.x64 && !d.box64) r.blockers.push_back("x86-64 translator unavailable");
   if ((g.graphics==Graphics::DX9 || g.graphics==Graphics::DX11) && !d.dxvk)
      r.blockers.push_back("DirectX graphics translation unavailable");
   if (g.graphics==Graphics::DX12) r.blockers.push_back("DX12 path unverified on Tegra X1");
 }
 if (g.graphics==Graphics::Software) r.suggestions.push_back("Prefer 720p or lower and benchmark frame times");
 else r.suggestions.push_back("Start at 540p low settings, measure FPS and thermal behavior");
 r.attempt = r.blockers.empty();
 return r;
}
}
