#pragma once
#include <string>
#include <vector>
#include <cstdint>
namespace steamnx {
enum class Platform { Windows, Linux, NativeArm };
enum class Graphics { Software, OpenGL, Vulkan, DX9, DX11, DX12 };
struct Game { std::string name; Platform platform; Graphics graphics; uint32_t ram_mb; bool anti_cheat; bool drm; bool x64; };
struct Device { uint32_t ram_mb=4096; bool linux_runtime=false; bool wine=false; bool box64=false; bool dxvk=false; bool native_arm=false; };
struct Result { bool attempt=false; std::string route; std::vector<std::string> blockers; std::vector<std::string> suggestions; };
Result evaluate(const Game& game, const Device& device);
}
