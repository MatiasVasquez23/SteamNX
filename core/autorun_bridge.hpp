#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace steamnx {
namespace autorun {

enum class Arch { Unknown, X86, X64, Arm64 };
enum class PeFormat { Unknown, PE32, PE32Plus };

struct PeInfo {
    bool valid = false;
    Arch arch = Arch::Unknown;
    PeFormat format = PeFormat::Unknown;
    uint16_t machine = 0;
    std::string error;
};

struct GameEntry {
    std::string exe_path;
    std::string name;
    std::string dir_path;
    std::string stem;
    PeInfo pe;
    bool has_sidecar = false;
    bool has_args = false;
};

struct RuntimeStatus {
    bool runtime_nro_found = false;
    std::string runtime_nro_path;
    bool drive_c_found = false;
    bool horizon_dlls_found = false;
    bool logs_dir_found = false;
    bool components_ready = false;
    std::vector<std::string> missing;

    bool ready() const {
        return runtime_nro_found && drive_c_found;
    }
};

struct SidecarOptions {
    bool use_dxvk = true;
    bool verbose = false;
    bool profile = false;
    std::string args;
};

const char* arch_label(Arch a);
const char* pe_format_label(PeFormat f);

PeInfo inspect_pe(const std::string& path);
RuntimeStatus probe_installation(const std::string& base_dir = "sdmc:/switch/wine");
std::vector<GameEntry> scan_games(const std::string& drive_c_dir = "sdmc:/switch/wine/drive_c",
                                  int max_depth = 3,
                                  size_t max_entries = 64);

std::string sidecar_path_for(const std::string& exe_path);
std::string args_path_for(const std::string& exe_path);
std::string log_path_for(const std::string& logs_dir, const std::string& exe_path);

bool write_sidecar(const std::string& exe_path, const SidecarOptions& opts, bool overwrite = false);
std::vector<std::string> read_log_tail(const std::string& log_path,
                                       size_t max_lines = 12,
                                       size_t max_line_len = 60);

}  // namespace autorun
}  // namespace steamnx
