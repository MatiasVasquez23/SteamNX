#include "autorun_bridge.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <sys/stat.h>

namespace steamnx {
namespace autorun {

namespace {

bool file_exists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}

bool dir_exists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

std::string to_lower_ascii(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

bool ends_with_ci(const std::string& value, const char* suffix) {
    size_t slen = std::strlen(suffix);
    if (value.size() < slen) return false;
    return to_lower_ascii(value.substr(value.size() - slen)) == suffix;
}

std::string join_path(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (a.back() == '/') return a + b;
    return a + "/" + b;
}

std::string parent_dir(const std::string& path) {
    size_t pos = path.find_last_of('/');
    if (pos == std::string::npos) return "";
    return path.substr(0, pos);
}

std::string basename_of(const std::string& path) {
    size_t pos = path.find_last_of('/');
    if (pos == std::string::npos) return path;
    return path.substr(pos + 1);
}

std::string stem_of(const std::string& filename) {
    size_t dot = filename.find_last_of('.');
    if (dot == std::string::npos || dot == 0) return filename;
    return filename.substr(0, dot);
}

uint16_t read_u16_le(const unsigned char* p) {
    return static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8);
}

uint32_t read_u32_le(const unsigned char* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

bool should_skip_dir(const std::string& name) {
    std::string lower = to_lower_ascii(name);
    return lower == "." || lower == ".." || lower == "windows" || lower == "dxvk" || lower == "dxvk64";
}

bool should_skip_exe(const std::string& name) {
    std::string lower = to_lower_ascii(name);
    if (lower == "autorun-setup.exe") return true;
    if (lower.find("unins") == 0) return true;
    if (lower.find("vcredist") == 0) return true;
    return false;
}

void scan_dir_recursive(const std::string& dir,
                        int depth,
                        int max_depth,
                        size_t max_entries,
                        std::vector<GameEntry>& out) {
    if (depth > max_depth || out.size() >= max_entries) return;
    DIR* d = opendir(dir.c_str());
    if (!d) return;

    struct dirent* ent = nullptr;
    while ((ent = readdir(d)) != nullptr && out.size() < max_entries) {
        std::string name(ent->d_name);
        if (name == "." || name == "..") continue;
        std::string full = join_path(dir, name);

        struct stat st;
        if (stat(full.c_str(), &st) != 0) continue;

        if (S_ISDIR(st.st_mode)) {
            if (!should_skip_dir(name) && depth < max_depth) {
                scan_dir_recursive(full, depth + 1, max_depth, max_entries, out);
            }
        } else if (S_ISREG(st.st_mode) && ends_with_ci(name, ".exe")) {
            if (should_skip_exe(name)) continue;
            PeInfo pe = inspect_pe(full);
            if (!pe.valid) continue;

            GameEntry entry;
            entry.exe_path = full;
            entry.dir_path = parent_dir(full);
            entry.stem = stem_of(name);
            entry.name = entry.stem;
            entry.pe = pe;
            entry.has_sidecar = file_exists(sidecar_path_for(full));
            entry.has_args = file_exists(args_path_for(full));
            out.push_back(entry);
        }
    }
    closedir(d);
}

}  // namespace

const char* arch_label(Arch a) {
    switch (a) {
        case Arch::X86: return "x86";
        case Arch::X64: return "x64";
        case Arch::Arm64: return "ARM64";
        default: return "desconocida";
    }
}

const char* pe_format_label(PeFormat f) {
    switch (f) {
        case PeFormat::PE32: return "PE32";
        case PeFormat::PE32Plus: return "PE32+";
        default: return "desconocido";
    }
}

PeInfo inspect_pe(const std::string& path) {
    PeInfo info;
    FILE* f = std::fopen(path.c_str(), "rb");
    if (!f) {
        info.error = "no se pudo abrir";
        return info;
    }

    unsigned char dos[64];
    if (std::fread(dos, 1, sizeof(dos), f) != sizeof(dos) || dos[0] != 'M' || dos[1] != 'Z') {
        std::fclose(f);
        info.error = "cabecera MZ ausente";
        return info;
    }

    uint32_t pe_offset = read_u32_le(dos + 0x3c);
    if (pe_offset > 16u * 1024u * 1024u) {
        std::fclose(f);
        info.error = "offset PE fuera de rango";
        return info;
    }

    if (std::fseek(f, static_cast<long>(pe_offset), SEEK_SET) != 0) {
        std::fclose(f);
        info.error = "fallo al posicionar en PE";
        return info;
    }

    unsigned char coff[24];
    if (std::fread(coff, 1, sizeof(coff), f) != sizeof(coff) ||
        coff[0] != 'P' || coff[1] != 'E' || coff[2] != 0 || coff[3] != 0) {
        std::fclose(f);
        info.error = "firma PE ausente";
        return info;
    }

    uint16_t machine = read_u16_le(coff + 4);
    uint16_t opt_size = read_u16_le(coff + 20);
    if (opt_size < 2 || opt_size > 4096) {
        std::fclose(f);
        info.error = "tamano opcional invalido";
        return info;
    }

    unsigned char magic_bytes[2];
    if (std::fread(magic_bytes, 1, 2, f) != 2) {
        std::fclose(f);
        info.error = "cabecera opcional truncada";
        return info;
    }
    std::fclose(f);

    uint16_t magic = read_u16_le(magic_bytes);
    if (magic == 0x010b) {
        info.format = PeFormat::PE32;
    } else if (magic == 0x020b) {
        info.format = PeFormat::PE32Plus;
    } else {
        info.error = "magic PE no soportado";
        return info;
    }

    info.machine = machine;
    switch (machine) {
        case 0x014c: info.arch = Arch::X86; break;
        case 0x8664: info.arch = Arch::X64; break;
        case 0xaa64: info.arch = Arch::Arm64; break;
        default: info.arch = Arch::Unknown; break;
    }

    info.valid = true;
    return info;
}

RuntimeStatus probe_installation(const std::string& base_dir) {
    RuntimeStatus st;
    const std::string primary = join_path(base_dir, "wine-nx-runtime.nro");
    const std::string fallback = join_path(base_dir, "autorun.nro");

    if (file_exists(primary)) {
        st.runtime_nro_found = true;
        st.runtime_nro_path = primary;
    } else if (file_exists(fallback)) {
        st.runtime_nro_found = true;
        st.runtime_nro_path = fallback;
    } else {
        st.missing.push_back("wine-nx-runtime.nro");
    }

    st.drive_c_found = dir_exists(join_path(base_dir, "drive_c"));
    if (!st.drive_c_found) st.missing.push_back("drive_c/");

    st.horizon_dlls_found = dir_exists(join_path(base_dir, "horizon-dlls"));
    if (!st.horizon_dlls_found) st.missing.push_back("horizon-dlls/");

    st.logs_dir_found = dir_exists(join_path(base_dir, "logs"));
    if (!st.logs_dir_found) st.missing.push_back("logs/");

    st.components_ready = file_exists(join_path(base_dir, "registry/components-1.done"));
    if (!st.components_ready) st.missing.push_back("registry/components-1.done");

    return st;
}

std::vector<GameEntry> scan_games(const std::string& drive_c_dir,
                                  int max_depth,
                                  size_t max_entries) {
    std::vector<GameEntry> out;
    if (!dir_exists(drive_c_dir)) return out;
    scan_dir_recursive(drive_c_dir, 0, max_depth, max_entries, out);
    std::sort(out.begin(), out.end(), [](const GameEntry& a, const GameEntry& b) {
        return to_lower_ascii(a.name) < to_lower_ascii(b.name);
    });
    return out;
}

std::string sidecar_path_for(const std::string& exe_path) {
    std::string dir = parent_dir(exe_path);
    std::string stem = stem_of(basename_of(exe_path));
    return join_path(dir, stem + ".wine-nx.txt");
}

std::string args_path_for(const std::string& exe_path) {
    std::string dir = parent_dir(exe_path);
    std::string stem = stem_of(basename_of(exe_path));
    return join_path(dir, stem + ".args.txt");
}

std::string log_path_for(const std::string& logs_dir, const std::string& exe_path) {
    std::string stem = stem_of(basename_of(exe_path));
    return join_path(logs_dir, stem + ".log");
}

bool write_sidecar(const std::string& exe_path, const SidecarOptions& opts, bool overwrite) {
    std::string spath = sidecar_path_for(exe_path);
    if (!overwrite && file_exists(spath)) {
        return true;
    }

    FILE* f = std::fopen(spath.c_str(), "wb");
    if (!f) return false;

    int rc = std::fprintf(f,
                          "d3d=%s\nverbose=%d\nprofile=%d\n",
                          opts.use_dxvk ? "dxvk" : "wined3d",
                          opts.verbose ? 1 : 0,
                          opts.profile ? 1 : 0);
    bool ok = rc > 0;
    if (std::fclose(f) != 0) ok = false;

    if (ok && !opts.args.empty()) {
        std::string apath = args_path_for(exe_path);
        if (overwrite || !file_exists(apath)) {
            FILE* af = std::fopen(apath.c_str(), "wb");
            if (af) {
                if (std::fprintf(af, "%s\n", opts.args.c_str()) <= 0) ok = false;
                if (std::fclose(af) != 0) ok = false;
            }
        }
    }
    return ok;
}

std::vector<std::string> read_log_tail(const std::string& log_path,
                                       size_t max_lines,
                                       size_t max_line_len) {
    std::vector<std::string> lines;
    FILE* f = std::fopen(log_path.c_str(), "rb");
    if (!f) return lines;

    char buf[512];
    while (std::fgets(buf, sizeof(buf), f) != nullptr) {
        std::string line(buf);
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
            line.pop_back();
        }
        if (line.empty()) continue;
        if (line.size() > max_line_len && max_line_len > 3) {
            line = line.substr(0, max_line_len - 3) + "...";
        }
        lines.push_back(line);
        if (lines.size() > max_lines) {
            lines.erase(lines.begin());
        }
    }
    std::fclose(f);
    return lines;
}

}  // namespace autorun
}  // namespace steamnx
