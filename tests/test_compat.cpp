#include "../core/compat.hpp"
#include <cassert>
#include <iostream>
using namespace steamnx;
int main(){
 Device d; d.native_arm=true;
 Game arm={"arm",Platform::NativeArm,Graphics::Software,128,false,false,false};
 assert(evaluate(arm,d).attempt);
 Game win={"win",Platform::Windows,Graphics::DX9,512,false,false,true};
 assert(!evaluate(win,d).attempt);
 d.linux_runtime=d.wine=d.box64=d.dxvk=true;
 assert(evaluate(win,d).attempt);
 win.drm=true; assert(!evaluate(win,d).attempt);
 win.drm=false; win.anti_cheat=true; assert(!evaluate(win,d).attempt);
 win.anti_cheat=false; win.ram_mb=8192; assert(!evaluate(win,d).attempt);
 win.ram_mb=512; win.graphics=Graphics::DX12; assert(!evaluate(win,d).attempt);
 Game linux={"linux",Platform::Linux,Graphics::OpenGL,256,false,false,true};
 assert(evaluate(linux,d).attempt);
 d.box64=false; assert(!evaluate(linux,d).attempt);
 std::cout<<"PASS: 9 compatibility assertions\n";
}
