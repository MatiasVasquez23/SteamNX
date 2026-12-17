#include "../core/autorun_bridge.hpp"

#include <cassert>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <vector>

namespace fs = std::filesystem;
using namespace steamnx::autorun;

static void write_u16(std::vector<unsigned char>& b, size_t off, uint16_t v) {
    b[off] = static_cast<unsigned char>(v & 0xff);
    b[off + 1] = static_cast<unsigned char>((v >> 8) & 0xff);
}

static void write_u32(std::vector<unsigned char>& b, size_t off, uint32_t v) {
    b[off] = static_cast<unsigned char>(v & 0xff);
    b[off + 1] = static_cast<unsigned char>((v >> 8) & 0xff);
    b[off + 2] = static_cast<unsigned char>((v >> 16) & 0xff);
    b[off + 3] = static_cast<unsigned char>((v >> 24) & 0xff);
}

static void write_fake_pe(const fs::path& p, uint16_t machine, uint16_t magic) {
    std::vector<unsigned char> data(512, 0);
    data[0] = 'M';
    data[1] = 'Z';
    write_u32(data, 0x3c, 128);
    data[128] = 'P';
    data[129] = 'E';
    data[130] = 0;
    data[131] = 0;
    write_u16(data, 132, machine);
    write_u16(data, 148, 224);
    write_u16(data, 152, magic);
    std::ofstream out(p, std::ios::binary);
    out.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
}

int main() {
    fs::path root = fs::temp_directory_path() / "steamnx_autorun_test";
    fs::remove_all(root);
    fs::create_directories(root / "drive_c" / "Games" / "OpenTTD");
    fs::create_directories(root / "drive_c" / "windows" / "system32");
    fs::create_directories(root / "horizon-dlls");
    fs::create_directories(root / "logs");
    fs::create_directories(root / "registry");

    RuntimeStatus st = probe_installation(root.string());
    assert(!st.ready());
    assert(!st.runtime_nro_found);
    assert(st.drive_c_found);

    { std::ofstream(root / "wine-nx-runtime.nro") << "dummy"; }
    { std::ofstream(root / "registry" / "components-1.done") << "1"; }
    st = probe_installation(root.string());
    assert(st.ready());
    assert(st.components_ready);
    assert(st.missing.empty());

    fs::path ottd = root / "drive_c" / "Games" / "OpenTTD" / "openttd.exe";
    fs::path x86_app = root / "drive_c" / "Games" / "retro.exe";
    fs::path sys_exe = root / "drive_c" / "windows" / "system32" / "kernel.exe";
    fs::path bad_exe = root / "drive_c" / "Games" / "broken.exe";
    write_fake_pe(ottd, 0x8664, 0x020b);
    write_fake_pe(x86_app, 0x014c, 0x010b);
    write_fake_pe(sys_exe, 0x8664, 0x020b);
    { std::ofstream(bad_exe) << "not a pe"; }

    PeInfo p1 = inspect_pe(ottd.string());
    assert(p1.valid && p1.arch == Arch::X64 && p1.format == PeFormat::PE32Plus);

    PeInfo p2 = inspect_pe(x86_app.string());
    assert(p2.valid && p2.arch == Arch::X86 && p2.format == PeFormat::PE32);

    PeInfo p3 = inspect_pe(bad_exe.string());
    assert(!p3.valid);

    auto games = scan_games((root / "drive_c").string(), 3, 16);
    assert(games.size() == 2);
    assert(games[0].name == "openttd");
    assert(games[1].name == "retro");

    SidecarOptions opts;
    opts.use_dxvk = true;
    opts.verbose = false;
    opts.profile = true;
    opts.args = "-f -m null";
    assert(write_sidecar(ottd.string(), opts, false));

    std::string sp = sidecar_path_for(ottd.string());
    assert(fs::exists(sp));
    assert(fs::exists(args_path_for(ottd.string())));

    { std::ofstream(sp) << "d3d=wined3d\n"; }
    assert(write_sidecar(ottd.string(), opts, false));
    {
        std::ifstream in(sp);
        std::string line;
        std::getline(in, line);
        assert(line == "d3d=wined3d");
    }

    fs::path logf = root / "logs" / "autorun_runtime.log";
    {
        std::ofstream lf(logf);
        for (int i = 1; i <= 20; ++i) lf << "[INFO] line " << i << "\n";
    }
    auto tail = read_log_tail(logf.string(), 5, 40);
    assert(tail.size() == 5);
    assert(tail.front() == "[INFO] line 16");
    assert(tail.back() == "[INFO] line 20");

    fs::remove_all(root);
    std::cout << "PASS: all autorun_bridge assertions\n";
    return 0;
}
