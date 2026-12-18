/* ijim_launcher.cpp — Cross-platform GUI launcher for Ziggurat64 (native N64 PC port).
 *
 * Uses SDL3 + SDL_Renderer + Dear ImGui + SDL_ShowOpenFileDialog.
 * Zero external DLLs required when linked against static SDL3.
 */

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#ifdef _WIN32
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  include <windows.h>
#  include <shlobj.h>
#else
#  include <errno.h>
#  include <fcntl.h>
#  include <sys/types.h>
#  include <sys/wait.h>
#  include <unistd.h>
#endif

namespace fs = std::filesystem;

static constexpr const char *kRetailUsaMd5 = "70de1eab508596b6bbefd168b5d07194";
static constexpr uint64_t     kRetailRomSize = 33554432ull;

/* =========================================================================
 * Minimal RFC 1321 MD5 for ROM verification
 * ========================================================================= */
namespace md5 {

struct Ctx {
    uint32_t state[4];
    uint64_t count;
    uint8_t  buf[64];
};

static inline uint32_t rotl32(uint32_t x, uint32_t n) {
    return (x << n) | (x >> (32u - n));
}

static void transform(uint32_t st[4], const uint8_t block[64]) {
    static const uint32_t k[64] = {
        0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,0xa8304613u,0xfd469501u,
        0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,
        0xf61e2562u,0xc040b340u,0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
        0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,0x676f02d9u,0x8d2a4c8au,
        0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,
        0x289b7ec6u,0xeaa127fau,0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
        0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,0xffeff47du,0x85845dd1u,
        0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u
    };
    static const uint32_t s[64] = {
        7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
        5, 9,14,20,5, 9,14,20,5, 9,14,20,5, 9,14,20,
        4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
        6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21
    };
    uint32_t m[16];
    for (int i = 0; i < 16; ++i) {
        m[i] = uint32_t(block[i * 4 + 0]) |
               (uint32_t(block[i * 4 + 1]) << 8) |
               (uint32_t(block[i * 4 + 2]) << 16) |
               (uint32_t(block[i * 4 + 3]) << 24);
    }
    uint32_t a = st[0], b = st[1], c = st[2], d = st[3];
    for (uint32_t i = 0; i < 64; ++i) {
        uint32_t f, g;
        if (i < 16)      { f = (b & c) | (~b & d); g = i; }
        else if (i < 32) { f = (d & b) | (~d & c); g = (5u * i + 1u) & 15u; }
        else if (i < 48) { f = b ^ c ^ d;          g = (3u * i + 5u) & 15u; }
        else             { f = c ^ (b | ~d);       g = (7u * i) & 15u; }
        uint32_t tmp = d;
        d = c;
        c = b;
        b = b + rotl32(a + f + k[i] + m[g], s[i]);
        a = tmp;
    }
    st[0] += a; st[1] += b; st[2] += c; st[3] += d;
}

static void init(Ctx &c) {
    c.state[0] = 0x67452301u;
    c.state[1] = 0xefcdab89u;
    c.state[2] = 0x98badcfeu;
    c.state[3] = 0x10325476u;
    c.count = 0;
}

static void update(Ctx &c, const uint8_t *data, size_t len) {
    size_t idx = size_t(c.count & 63u);
    c.count += len;
    size_t i = 0;
    if (idx > 0) {
        size_t take = std::min(len, 64u - idx);
        std::memcpy(c.buf + idx, data, take);
        idx += take;
        i += take;
        if (idx == 64u) {
            transform(c.state, c.buf);
            idx = 0;
        }
    }
    while (i + 64u <= len) {
        transform(c.state, data + i);
        i += 64u;
    }
    if (i < len) {
        std::memcpy(c.buf + idx, data + i, len - i);
    }
}

static std::string finish_hex(Ctx &c) {
    uint64_t bit_len = c.count * 8ull;
    uint8_t pad = 0x80u;
    update(c, &pad, 1);
    uint8_t zero = 0x00u;
    while ((c.count & 63u) != 56u) {
        update(c, &zero, 1);
    }
    uint8_t len_bytes[8];
    for (int i = 0; i < 8; ++i) {
        len_bytes[i] = uint8_t((bit_len >> (i * 8)) & 0xFFu);
    }
    update(c, len_bytes, 8);
    char hex[33];
    for (int i = 0; i < 4; ++i) {
        for (int b = 0; b < 4; ++b) {
            uint8_t v = uint8_t((c.state[i] >> (b * 8)) & 0xFFu);
            std::snprintf(hex + (i * 4 + b) * 2, 3, "%02x", v);
        }
    }
    hex[32] = '\0';
    return std::string(hex);
}

} // namespace md5

/* =========================================================================
 * Paths, Config & Executable Discovery
 * ========================================================================= */
enum class RomStatus {
    None,
    Checking,
    VerifiedRetail,
    UnverifiedZ64,
    ByteSwapped,
    Invalid
};

struct RomCheckResult {
    RomStatus   status = RomStatus::None;
    std::string path;
    std::string md5;
    std::string detail;
    uint64_t    size = 0;
};

struct DiscoveredTargets {
    fs::path pc_port_exe;
    fs::path pc_port_dir;
};

static fs::path get_config_path() {
#ifdef _WIN32
    const char *local_app = std::getenv("LOCALAPPDATA");
    if (local_app && local_app[0]) {
        return fs::path(local_app) / "ijim_launcher" / "launcher.cfg";
    }
    return fs::path("launcher.cfg");
#else
    const char *xdg = std::getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0]) {
        return fs::path(xdg) / "ijim_launcher" / "launcher.cfg";
    }
    const char *home = std::getenv("HOME");
    if (home && home[0]) {
        return fs::path(home) / ".config" / "ijim_launcher" / "launcher.cfg";
    }
    return fs::path("launcher.cfg");
#endif
}

struct LauncherConfig {
    std::string rom_path;
    std::string last_mode = "pc_port";
    bool        close_on_launch = true;
};

static std::string trim_str(const std::string &s) {
    size_t a = 0, b = s.size();
    while (a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}

static LauncherConfig load_config() {
    LauncherConfig cfg;
    fs::path p = get_config_path();
    std::ifstream in(p);
    if (!in) return cfg;
    std::string line;
    while (std::getline(in, line)) {
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string k = trim_str(line.substr(0, eq));
        std::string v = trim_str(line.substr(eq + 1));
        if (k == "rom_path") cfg.rom_path = v;
        else if (k == "last_mode") cfg.last_mode = v;
        else if (k == "close_on_launch") cfg.close_on_launch = (v != "0");
    }
    return cfg;
}

static void save_config(const LauncherConfig &cfg) {
    fs::path p = get_config_path();
    std::error_code ec;
    if (p.has_parent_path()) {
        fs::create_directories(p.parent_path(), ec);
    }
    std::ofstream out(p, std::ios::trunc);
    if (!out) return;
    out << "rom_path=" << cfg.rom_path << "\n";
    out << "last_mode=" << cfg.last_mode << "\n";
    out << "close_on_launch=" << (cfg.close_on_launch ? "1" : "0") << "\n";
}

static bool file_exists_ok(const fs::path &p) {
    std::error_code ec;
    return !p.empty() && fs::is_regular_file(p, ec);
}

static DiscoveredTargets discover_targets(const fs::path &base_dir) {
    DiscoveredTargets t;
#ifdef _WIN32
    const char *pc_name = "pc_port_boot.exe";
#else
    const char *pc_name = "pc_port_boot";
#endif

    // Search order for PC port binary
    const std::vector<fs::path> pc_candidates = {
        base_dir / "pc_port" / pc_name,
        base_dir / pc_name,
        base_dir / "pc_port" / "build_win" / pc_name,
        base_dir / "pc_port" / "build_interactive" / pc_name,
        base_dir / ".." / "pc_port" / pc_name,
        base_dir / ".." / "pc_port" / "build_win" / pc_name,
        base_dir / ".." / "pc_port" / "build_interactive" / pc_name,
        base_dir / ".." / ".." / "pc_port" / "build_win" / pc_name,
        base_dir / ".." / ".." / "pc_port" / "build_interactive" / pc_name,
    };
    for (const auto &cand : pc_candidates) {
        if (file_exists_ok(cand)) {
            std::error_code ec;
            t.pc_port_exe = fs::weakly_canonical(cand, ec);
            if (ec) t.pc_port_exe = cand;
            t.pc_port_dir = t.pc_port_exe.parent_path();
            break;
        }
    }

    return t;
}

static std::string auto_detect_rom(const fs::path &base_dir) {
    // Scan common sibling folders for any 32 MiB .z64 ROM without hardcoding filenames
    const std::vector<fs::path> scan_dirs = {
        base_dir,
        base_dir / "pc_port",
        base_dir / "..",
    };
    for (const auto &dir : scan_dirs) {
        std::error_code ec;
        for (const auto &ent : fs::directory_iterator(dir, ec)) {
            if (!ent.is_regular_file(ec)) continue;
            auto ext = ent.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (ext == ".z64" && ent.file_size(ec) == kRetailRomSize) {
                auto canon = fs::weakly_canonical(ent.path(), ec);
                return (ec ? ent.path() : canon).string();
            }
        }
    }
    const std::vector<fs::path> dev_candidates = {
        base_dir / "decomp" / "build" / "ijim.z64",
        base_dir / ".." / "decomp" / "build" / "ijim.z64",
        base_dir / ".." / ".." / "decomp" / "build" / "ijim.z64",
    };
    for (const auto &p : dev_candidates) {
        if (file_exists_ok(p)) {
            std::error_code ec;
            auto canon = fs::weakly_canonical(p, ec);
            return (ec ? p : canon).string();
        }
    }
    return {};
}

static RomCheckResult check_rom_file(const std::string &path_str) {
    RomCheckResult res;
    res.path = path_str;
    if (path_str.empty()) {
        res.status = RomStatus::None;
        res.detail = "Select a compatible 32 MiB N64 .z64 ROM (USA, MD5 70de1eab...).";
        return res;
    }

    fs::path p(path_str);
    std::error_code ec;
    if (!fs::is_regular_file(p, ec)) {
        res.status = RomStatus::Invalid;
        res.detail = "File does not exist.";
        return res;
    }
    res.size = fs::file_size(p, ec);
    if (ec || res.size < 4096) {
        res.status = RomStatus::Invalid;
        res.detail = "File is too small to be an N64 ROM.";
        return res;
    }

    std::ifstream in(p, std::ios::binary);
    if (!in) {
        res.status = RomStatus::Invalid;
        res.detail = "Unable to open file for reading.";
        return res;
    }

    uint8_t hdr[64] = {};
    in.read(reinterpret_cast<char *>(hdr), sizeof(hdr));
    if (in.gcount() < 64) {
        res.status = RomStatus::Invalid;
        res.detail = "Unable to read ROM header.";
        return res;
    }

    const uint32_t magic = (uint32_t(hdr[0]) << 24) | (uint32_t(hdr[1]) << 16) |
                           (uint32_t(hdr[2]) << 8) | uint32_t(hdr[3]);
    if (magic == 0x37804012u || magic == 0x40123780u) {
        res.status = RomStatus::ByteSwapped;
        res.detail = "Byte-swapped (.v64 / .n64) ROM detected. Please convert to big-endian .z64.";
        return res;
    }
    if (magic != 0x80371240u) {
        res.status = RomStatus::Invalid;
        res.detail = "Not a valid big-endian N64 (.z64) ROM header.";
        return res;
    }

    // Stream full MD5
    in.seekg(0, std::ios::beg);
    md5::Ctx ctx;
    md5::init(ctx);
    std::vector<uint8_t> buf(256 * 1024);
    while (in) {
        in.read(reinterpret_cast<char *>(buf.data()), std::streamsize(buf.size()));
        std::streamsize got = in.gcount();
        if (got > 0) {
            md5::update(ctx, buf.data(), size_t(got));
        }
    }
    res.md5 = md5::finish_hex(ctx);

    if (res.size == kRetailRomSize && res.md5 == kRetailUsaMd5) {
        res.status = RomStatus::VerifiedRetail;
        res.detail = "Verified compatible USA N64 ROM (32 MiB .z64, MD5 matches).";
    } else if (res.size == kRetailRomSize) {
        res.status = RomStatus::UnverifiedZ64;
        res.detail = "32 MiB .z64 ROM (unrecognized MD5: " + res.md5.substr(0, 12) + "...).";
    } else {
        res.status = RomStatus::UnverifiedZ64;
        res.detail = "Non-standard size (" + std::to_string(res.size / (1024 * 1024)) +
                     " MiB .z64, MD5: " + res.md5.substr(0, 12) + "...).";
    }
    return res;
}

/* =========================================================================
 * Cross-platform Child Process Spawning
 * ========================================================================= */
struct ChildProcess {
    bool        running = false;
    std::string label;
    std::string log_path;
#ifdef _WIN32
    HANDLE      hProcess = nullptr;
#else
    pid_t       pid = -1;
#endif
};

#ifdef _WIN32
static std::wstring utf8_to_wide(const std::string &s) {
    if (s.empty()) return {};
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), int(s.size()), nullptr, 0);
    std::wstring out(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), int(s.size()), out.data(), n);
    return out;
}

static std::wstring quote_win_arg(const std::wstring &arg) {
    if (!arg.empty() && arg.find_first_of(L" \t\n\v\"") == std::wstring::npos) {
        return arg;
    }
    std::wstring out = L"\"";
    size_t bs = 0;
    for (wchar_t ch : arg) {
        if (ch == L'\\') {
            ++bs;
        } else if (ch == L'"') {
            out.append(bs * 2 + 1, L'\\');
            out.push_back(L'"');
            bs = 0;
        } else {
            if (bs) { out.append(bs, L'\\'); bs = 0; }
            out.push_back(ch);
        }
    }
    if (bs) out.append(bs * 2, L'\\');
    out.push_back(L'"');
    return out;
}

static std::vector<wchar_t> build_win_env(
    const std::vector<std::pair<std::wstring, std::wstring>> &overrides,
    const std::vector<std::wstring> &removals)
{
    std::vector<std::pair<std::wstring, std::wstring>> entries;
    auto eq_ci = [](const std::wstring &a, const std::wstring &b) {
        return _wcsicmp(a.c_str(), b.c_str()) == 0;
    };

    LPWCH raw = GetEnvironmentStringsW();
    if (raw) {
        const wchar_t *p = raw;
        while (*p) {
            std::wstring entry(p);
            p += entry.size() + 1;
            auto eq = entry.find(L'=');
            if (eq == std::wstring::npos || eq == 0) {
                entries.emplace_back(entry, L"");
                continue;
            }
            std::wstring k = entry.substr(0, eq);
            std::wstring v = entry.substr(eq + 1);
            bool skip = false;
            for (const auto &r : removals) {
                if (eq_ci(k, r)) { skip = true; break; }
            }
            for (const auto &o : overrides) {
                if (eq_ci(k, o.first)) { skip = true; break; }
            }
            if (!skip) entries.emplace_back(std::move(k), std::move(v));
        }
        FreeEnvironmentStringsW(raw);
    }
    for (const auto &o : overrides) {
        entries.push_back(o);
    }

    std::vector<wchar_t> block;
    for (const auto &kv : entries) {
        if (kv.second.empty() && kv.first.find(L'=') != std::wstring::npos) {
            block.insert(block.end(), kv.first.begin(), kv.first.end());
        } else {
            block.insert(block.end(), kv.first.begin(), kv.first.end());
            block.push_back(L'=');
            block.insert(block.end(), kv.second.begin(), kv.second.end());
        }
        block.push_back(L'\0');
    }
    block.push_back(L'\0');
    return block;
}
#endif

static bool launch_process(
    const std::string &label,
    const fs::path &exe,
    const fs::path &cwd,
    const std::vector<std::string> &args,
    const std::vector<std::pair<std::string, std::string>> &env_set,
    const std::vector<std::string> &env_unset,
    const fs::path &log_file,
    ChildProcess &out_proc,
    std::string &out_err)
{
    out_proc.label = label;
    out_proc.log_path = log_file.string();

#ifdef _WIN32
    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;

    HANDLE hNul = CreateFileW(L"NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                              &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    HANDLE hLog = CreateFileW(log_file.wstring().c_str(), GENERIC_WRITE,
                              FILE_SHARE_READ | FILE_SHARE_WRITE,
                              &sa, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hLog == INVALID_HANDLE_VALUE) {
        if (hNul != INVALID_HANDLE_VALUE) CloseHandle(hNul);
        out_err = "Failed to open log file: " + log_file.string();
        return false;
    }

    std::wstring cmd = quote_win_arg(exe.wstring());
    for (const auto &a : args) {
        cmd.push_back(L' ');
        cmd += quote_win_arg(utf8_to_wide(a));
    }

    std::vector<std::pair<std::wstring, std::wstring>> wset;
    for (const auto &kv : env_set) {
        wset.emplace_back(utf8_to_wide(kv.first), utf8_to_wide(kv.second));
    }
    std::vector<std::wstring> wunset;
    for (const auto &k : env_unset) {
        wunset.push_back(utf8_to_wide(k));
    }
    auto env_block = build_win_env(wset, wunset);

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    si.hStdOutput = (hNul != INVALID_HANDLE_VALUE) ? hNul : hLog;
    si.hStdError = hLog;

    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> cmd_mut(cmd.begin(), cmd.end());
    cmd_mut.push_back(L'\0');

    BOOL ok = CreateProcessW(
        exe.wstring().c_str(),
        cmd_mut.data(),
        nullptr,
        nullptr,
        TRUE,
        CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW,
        env_block.data(),
        cwd.wstring().c_str(),
        &si,
        &pi);

    if (hNul != INVALID_HANDLE_VALUE) CloseHandle(hNul);
    CloseHandle(hLog);

    if (!ok) {
        DWORD err = GetLastError();
        out_err = "CreateProcess failed (Win32 error " + std::to_string(err) + ") for " + exe.string();
        return false;
    }
    CloseHandle(pi.hThread);
    out_proc.hProcess = pi.hProcess;
    out_proc.running = true;
    return true;
#else
    pid_t pid = fork();
    if (pid < 0) {
        out_err = std::string("fork() failed: ") + std::strerror(errno);
        return false;
    }
    if (pid == 0) {
        if (chdir(cwd.c_str()) != 0) _exit(126);
        int fd_nul = open("/dev/null", O_WRONLY);
        int fd_log = open(log_file.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd_nul >= 0) { dup2(fd_nul, STDOUT_FILENO); close(fd_nul); }
        if (fd_log >= 0) { dup2(fd_log, STDERR_FILENO); close(fd_log); }

        for (const auto &k : env_unset) unsetenv(k.c_str());
        for (const auto &kv : env_set) setenv(kv.first.c_str(), kv.second.c_str(), 1);

        std::vector<std::string> argv_store;
        argv_store.push_back(exe.string());
        for (const auto &a : args) argv_store.push_back(a);
        std::vector<char *> argv_ptrs;
        for (auto &s : argv_store) argv_ptrs.push_back(s.data());
        argv_ptrs.push_back(nullptr);

        execv(exe.c_str(), argv_ptrs.data());
        _exit(127);
    }
    out_proc.pid = pid;
    out_proc.running = true;
    return true;
#endif
}

static bool poll_child_finished(ChildProcess &proc, int &out_exit_code) {
    if (!proc.running) return false;
#ifdef _WIN32
    DWORD wr = WaitForSingleObject(proc.hProcess, 0);
    if (wr == WAIT_OBJECT_0) {
        DWORD code = 0;
        GetExitCodeProcess(proc.hProcess, &code);
        CloseHandle(proc.hProcess);
        proc.hProcess = nullptr;
        proc.running = false;
        out_exit_code = int(code);
        return true;
    }
    return false;
#else
    int status = 0;
    pid_t r = waitpid(proc.pid, &status, WNOHANG);
    if (r == proc.pid) {
        proc.pid = -1;
        proc.running = false;
        if (WIFEXITED(status)) out_exit_code = WEXITSTATUS(status);
        else if (WIFSIGNALED(status)) out_exit_code = 128 + WTERMSIG(status);
        else out_exit_code = -1;
        return true;
    }
    return false;
#endif
}

static void detach_child(ChildProcess &proc) {
#ifdef _WIN32
    if (proc.hProcess) {
        CloseHandle(proc.hProcess);
        proc.hProcess = nullptr;
    }
#endif
    proc.running = false;
}

/* =========================================================================
 * UI Styling & File Dialog State
 * ========================================================================= */
struct DialogState {
    std::mutex  mu;
    bool        has_result = false;
    std::string picked_path;
};

static void SDLCALL on_rom_dialog_done(void *userdata, const char *const *filelist, int /*filter*/) {
    auto *ds = static_cast<DialogState *>(userdata);
    if (!ds || !filelist || !filelist[0]) return;
    std::lock_guard<std::mutex> lk(ds->mu);
    ds->picked_path = filelist[0];
    ds->has_result = true;
}

static constexpr float kBaseWinW = 680.0f;
static constexpr float kBaseWinH = 445.0f;

static float compute_ui_scale(SDL_Window *window) {
    float ds = SDL_GetWindowDisplayScale(window);
    float pd = SDL_GetWindowPixelDensity(window);
    if (ds <= 0.0f) ds = 1.0f;
    if (pd <= 0.0f) pd = 1.0f;
    float s = ds / pd;
    return (s < 0.5f) ? 1.0f : s;
}

static void load_ui_font(ImGuiIO &io) {
    static const char *kFontCandidates[] = {
#ifdef _WIN32
        "C:\\Windows\\Fonts\\segoeui.ttf",
        "C:\\Windows\\Fonts\\arial.ttf",
#else
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/noto/NotoSans-Regular.ttf",
#endif
    };
    for (const char *path : kFontCandidates) {
        if (file_exists_ok(path)) {
            if (io.Fonts->AddFontFromFileTTF(path, 16.0f)) {
                return;
            }
        }
    }
    ImFontConfig fc;
    fc.SizePixels = 15.0f;
    io.Fonts->AddFontDefault(&fc);
}

static void apply_indy_theme(float ui_scale) {
    ImGuiStyle &s = ImGui::GetStyle();
    s = ImGuiStyle();
    s.WindowRounding = 0.0f;
    s.ChildRounding = 8.0f;
    s.FrameRounding = 5.0f;
    s.GrabRounding = 4.0f;
    s.WindowPadding = ImVec2(22.0f, 18.0f);
    s.FramePadding = ImVec2(10.0f, 7.0f);
    s.ItemSpacing = ImVec2(10.0f, 9.0f);

    ImVec4 *c = s.Colors;
    c[ImGuiCol_WindowBg]        = ImVec4(0.10f, 0.095f, 0.09f, 1.00f);
    c[ImGuiCol_ChildBg]         = ImVec4(0.145f, 0.135f, 0.125f, 1.00f);
    c[ImGuiCol_Border]          = ImVec4(0.32f, 0.27f, 0.20f, 0.70f);
    c[ImGuiCol_Text]            = ImVec4(0.95f, 0.92f, 0.86f, 1.00f);
    c[ImGuiCol_TextDisabled]    = ImVec4(0.60f, 0.56f, 0.50f, 1.00f);
    c[ImGuiCol_FrameBg]         = ImVec4(0.18f, 0.165f, 0.15f, 1.00f);
    c[ImGuiCol_FrameBgHovered]  = ImVec4(0.24f, 0.22f, 0.19f, 1.00f);
    c[ImGuiCol_FrameBgActive]   = ImVec4(0.28f, 0.25f, 0.21f, 1.00f);
    c[ImGuiCol_Button]          = ImVec4(0.64f, 0.45f, 0.17f, 1.00f);
    c[ImGuiCol_ButtonHovered]   = ImVec4(0.76f, 0.55f, 0.22f, 1.00f);
    c[ImGuiCol_ButtonActive]    = ImVec4(0.52f, 0.36f, 0.13f, 1.00f);
    c[ImGuiCol_CheckMark]       = ImVec4(0.95f, 0.75f, 0.30f, 1.00f);
    c[ImGuiCol_Separator]       = ImVec4(0.32f, 0.27f, 0.20f, 0.65f);

    s.ScaleAllSizes(ui_scale);
    s.FontSizeBase = 16.0f;
    s.FontScaleDpi = ui_scale;
}

/* =========================================================================
 * Main Application
 * ========================================================================= */
int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    const char *raw_base = SDL_GetBasePath();
    fs::path base_dir = raw_base ? fs::path(raw_base) : fs::current_path();
    if (base_dir.filename().empty() && base_dir.has_parent_path()) {
        base_dir = base_dir.parent_path();
    }

    DiscoveredTargets targets = discover_targets(base_dir);
    LauncherConfig cfg = load_config();
    if (cfg.rom_path.empty() || !file_exists_ok(cfg.rom_path)) {
        std::string found = auto_detect_rom(base_dir);
        if (!found.empty()) {
            cfg.rom_path = found;
        }
    }

    SDL_Window *window = SDL_CreateWindow(
        "Ziggurat64 — Launcher",
        int(kBaseWinW), int(kBaseWinH),
        SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY);
    if (!window) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    float ui_scale = compute_ui_scale(window);
    SDL_SetWindowSize(
        window,
        int(std::lround(kBaseWinW * ui_scale)),
        int(std::lround(kBaseWinH * ui_scale)));
    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(window);

    SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    SDL_SetRenderVSync(renderer, 1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr; // Don't clutter folder with imgui.ini
    load_ui_font(io);
    apply_indy_theme(ui_scale);

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    // Async ROM checker
    std::mutex rom_mu;
    RomCheckResult rom_info;
    std::atomic<uint64_t> rom_gen{0};
    std::thread rom_thread;

    char rom_buf[1024] = {};
    auto trigger_rom_check = [&](const std::string &new_path) {
        std::snprintf(rom_buf, sizeof(rom_buf), "%s", new_path.c_str());
        cfg.rom_path = new_path;
        save_config(cfg);

        uint64_t gen = ++rom_gen;
        {
            std::lock_guard<std::mutex> lk(rom_mu);
            rom_info.path = new_path;
            rom_info.status = new_path.empty() ? RomStatus::None : RomStatus::Checking;
            rom_info.detail = new_path.empty()
                ? "Select a compatible 32 MiB N64 .z64 ROM (USA, MD5 70de1eab...)."
                : "Verifying ROM (computing MD5)...";
        }
        if (rom_thread.joinable()) rom_thread.join();
        if (!new_path.empty()) {
            rom_thread = std::thread([&, new_path, gen]() {
                RomCheckResult r = check_rom_file(new_path);
                if (rom_gen.load() == gen) {
                    std::lock_guard<std::mutex> lk(rom_mu);
                    rom_info = std::move(r);
                }
            });
        }
    };

    trigger_rom_check(cfg.rom_path);

    DialogState dialog_state;
    ChildProcess child;
    std::string status_banner;
    bool status_is_error = false;
    bool quit = false;

    auto do_launch = [&]() {
        std::string err;
        cfg.last_mode = "pc_port";
        save_config(cfg);
        std::vector<std::string> args = {
            "--interactive",
            "--seconds=0",
            "--rom=" + cfg.rom_path,
        };
        bool ok = launch_process(
            "PC Port",
            targets.pc_port_exe,
            targets.pc_port_dir,
            args,
            {},
            { "SDL_VIDEODRIVER" },
            targets.pc_port_dir / "pcport_stderr.log",
            child,
            err);

        if (!ok) {
            status_banner = err;
            status_is_error = true;
        } else if (cfg.close_on_launch) {
            detach_child(child);
            quit = true;
        } else {
            status_banner = "Running " + child.label + "...";
            status_is_error = false;
        }
    };

    while (!quit) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            ImGui_ImplSDL3_ProcessEvent(&ev);
            if (ev.type == SDL_EVENT_QUIT) {
                quit = true;
            } else if (ev.type == SDL_EVENT_DROP_FILE && ev.drop.data) {
                trigger_rom_check(ev.drop.data);
            } else if (ev.type == SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED) {
                float new_scale = compute_ui_scale(window);
                if (std::fabs(new_scale - ui_scale) > 0.01f) {
                    ui_scale = new_scale;
                    apply_indy_theme(ui_scale);
                    SDL_SetWindowSize(
                        window,
                        int(std::lround(kBaseWinW * ui_scale)),
                        int(std::lround(kBaseWinH * ui_scale)));
                }
            }
        }

        // Check native file dialog callback
        {
            std::string picked;
            {
                std::lock_guard<std::mutex> lk(dialog_state.mu);
                if (dialog_state.has_result) {
                    picked = std::move(dialog_state.picked_path);
                    dialog_state.has_result = false;
                }
            }
            if (!picked.empty()) {
                trigger_rom_check(picked);
            }
        }

        // Poll running child if launcher stayed open
        if (child.running) {
            int exit_code = 0;
            if (poll_child_finished(child, exit_code)) {
                if (exit_code == 0) {
                    status_banner = child.label + " exited cleanly.";
                    status_is_error = false;
                } else {
                    status_banner = child.label + " exited with code " +
                                    std::to_string(exit_code) + " (see " + child.log_path + ")";
                    status_is_error = true;
                }
            }
        }

        RomCheckResult cur_rom;
        {
            std::lock_guard<std::mutex> lk(rom_mu);
            cur_rom = rom_info;
        }

        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        const ImGuiStyle &style = ImGui::GetStyle();
        int win_w = 0, win_h = 0;
        SDL_GetWindowSize(window, &win_w, &win_h);
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(float(win_w), float(win_h)));
        ImGui::Begin("##LauncherRoot", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                     ImGuiWindowFlags_NoBringToFrontOnFocus |
                     ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

        // Header
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.95f, 0.77f, 0.34f, 1.00f));
        ImGui::PushFont(nullptr, style.FontSizeBase * 1.45f);
        ImGui::TextUnformatted("Ziggurat64");
        ImGui::PopFont();
        ImGui::PopStyleColor();
        ImGui::TextDisabled("Unofficial native PC port launcher — select your compatible N64 .z64 ROM.");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        // ROM Selection Section
        ImGui::TextUnformatted("Game ROM (.z64)");
        float browse_w = 112.0f * ui_scale;
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - browse_w - style.ItemSpacing.x);
        if (ImGui::InputText("##RomPath", rom_buf, sizeof(rom_buf),
                             ImGuiInputTextFlags_EnterReturnsTrue)) {
            trigger_rom_check(rom_buf);
        }
        ImGui::SameLine();
        if (ImGui::Button("Browse...", ImVec2(browse_w, 0))) {
            static const SDL_DialogFileFilter filters[] = {
                { "N64 ROM (*.z64)", "z64" },
                { "All N64 ROMs (*.z64;*.n64;*.v64)", "z64;n64;v64" },
                { "All Files", "*" },
            };
            std::string start_dir;
            if (!cfg.rom_path.empty()) {
                fs::path rp(cfg.rom_path);
                if (rp.has_parent_path()) start_dir = rp.parent_path().string();
            }
            if (start_dir.empty()) start_dir = base_dir.string();
            SDL_ShowOpenFileDialog(
                on_rom_dialog_done, &dialog_state, window,
                filters, 3, start_dir.c_str(), false);
        }

        // ROM Status Badge
        ImVec4 badge_col(0.65f, 0.62f, 0.56f, 1.0f);
        if (cur_rom.status == RomStatus::VerifiedRetail)     badge_col = ImVec4(0.36f, 0.85f, 0.45f, 1.0f);
        else if (cur_rom.status == RomStatus::UnverifiedZ64) badge_col = ImVec4(0.95f, 0.76f, 0.28f, 1.0f);
        else if (cur_rom.status == RomStatus::ByteSwapped ||
                 cur_rom.status == RomStatus::Invalid)       badge_col = ImVec4(0.95f, 0.36f, 0.34f, 1.0f);
        ImGui::PushStyleColor(ImGuiCol_Text, badge_col);
        ImGui::TextWrapped("%s", cur_rom.detail.c_str());
        ImGui::PopStyleColor();

        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        // Native PC Port Card (sized to fill remaining height above footer with zero overflow)
        const bool rom_ready = (cur_rom.status == RomStatus::VerifiedRetail ||
                                cur_rom.status == RomStatus::UnverifiedZ64);
        const bool pc_avail = !targets.pc_port_exe.empty();
        const float btn_h = 40.0f * ui_scale;
        const float footer_reserve =
            2.0f * style.ItemSpacing.y + ImGui::GetFrameHeight() +
            (status_banner.empty() ? 0.0f : (style.ItemSpacing.y + ImGui::GetTextLineHeight()));
        const float card_h = std::max(135.0f * ui_scale,
                                      ImGui::GetContentRegionAvail().y - footer_reserve);
        const ImGuiWindowFlags card_flags =
            ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

        ImGui::BeginChild("##CardPCPort", ImVec2(0.0f, card_h), ImGuiChildFlags_Borders, card_flags);
        {
            ImGui::TextWrapped(
                "Unofficial native PC port with RT64 renderer, 60 FPS physics, variable up to "
                "120 FPS rendering, widescreen support, HD HUD text, and cross-version save states.");
            ImGui::Spacing();
            ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
            ImGui::TextWrapped(
                "Not affiliated with or endorsed by Lucasfilm Ltd., Disney, Factor 5, or Nintendo.");
            ImGui::PopStyleColor();

            const float card_footer_h = ImGui::GetTextLineHeightWithSpacing() + btn_h;
            const float footer_y = ImGui::GetWindowHeight() - style.WindowPadding.y - card_footer_h;
            if (ImGui::GetCursorPosY() < footer_y) {
                ImGui::SetCursorPosY(footer_y);
            }
            if (!pc_avail) {
                ImGui::TextColored(ImVec4(0.95f, 0.40f, 0.36f, 1.0f), "pc_port_boot binary not found");
            } else {
                ImGui::TextDisabled("Ready (%s)", targets.pc_port_exe.filename().string().c_str());
            }

            ImGui::BeginDisabled(!rom_ready || !pc_avail || child.running);
            if (ImGui::Button("Play", ImVec2(-1.0f, btn_h))) {
                do_launch();
            }
            ImGui::EndDisabled();
        }
        ImGui::EndChild();

        ImGui::Spacing();

        // Bottom Bar: Options & Status
        if (ImGui::Checkbox("Close launcher when game starts", &cfg.close_on_launch)) {
            save_config(cfg);
        }
        ImGui::SameLine();
        ImGui::TextDisabled("  Tip: drag & drop a .z64 ROM onto this window");

        if (!status_banner.empty()) {
            ImVec4 scol = status_is_error
                ? ImVec4(0.95f, 0.38f, 0.35f, 1.0f)
                : ImVec4(0.55f, 0.85f, 0.60f, 1.0f);
            ImGui::TextColored(scol, "%s", status_banner.c_str());
        }

        ImGui::End();

        ImGui::Render();
        SDL_SetRenderDrawColor(renderer, 25, 24, 23, 255);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);
    }

    if (rom_thread.joinable()) rom_thread.join();
    detach_child(child);

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
