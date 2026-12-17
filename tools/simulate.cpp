#include "../core/compat.hpp"
#include <iostream>
#include <vector>
using namespace steamnx;
int main() {
 // Synthetic workloads: test cases, NOT real Steam compatibility claims.
 std::vector<Game> games={
 {"Synthetic native ARM demo",Platform::NativeArm,Graphics::Software,256,false,false,false},
 {"Synthetic lightweight Windows x64 DX9",Platform::Windows,Graphics::DX9,512,false,false,true},
 {"Synthetic lightweight Linux x64 OpenGL",Platform::Linux,Graphics::OpenGL,512,false,false,true},
 {"Synthetic Windows DX12 anti-cheat",Platform::Windows,Graphics::DX12,8192,true,true,true}};
 Device horizon; horizon.native_arm=true;
 Device hypothetical=horizon; hypothetical.linux_runtime=true; hypothetical.wine=true; hypothetical.box64=true; hypothetical.dxvk=true;
 for (auto& pair : {std::pair<const char*,Device>{"CURRENT HORIZON PROTOTYPE",horizon}, {"HYPOTHETICAL INTEGRATED RUNTIME",hypothetical}}) {
  std::cout<<"\n"<<pair.first<<"\n";
  for(auto& g:games){auto r=evaluate(g,pair.second);
   std::cout<<g.name<<" | "<<(r.attempt?"ELIGIBLE FOR ATTEMPT":"BLOCKED")<<" | "<<r.route<<"\n";
   for(auto& b:r.blockers) std::cout<<"  blocker: "<<b<<"\n";
  }
 }
}
