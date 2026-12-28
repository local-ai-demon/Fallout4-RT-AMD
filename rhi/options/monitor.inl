// F4RHI_MONITOR (Settings > Display, "Monitor"): the screen the game's window is on. auto: where the game puts it
// (iLocation X / Y), untouched. 1 to 7: that screen, by the number in its device name (\\.\DISPLAYn).
// A borderless window is made to fill the screen; one with a title bar is only centred on it. The picture keeps the
// resolution the game is set to (iSize W / H) and the swap chain stretches it to the window, as for the emulated
// fullscreen (rhi\native\n11_device.h, SetFullscreenState). So the window can move while the game runs, and a desktop
// whose scaling makes a screen look larger than it is (Xwayland under GNOME) does not make the game draw more.
// A picture of another shape than the screen's keeps its shape, in the middle of the screen.
extern "C" void N11_KeepPicture(unsigned width, unsigned height);   // native\n11.cpp
namespace monopt {
struct Screen { int number; RECT rc; bool primary; int hz; char device[32]; char name[40]; };
static bool g_moved; static RECT g_before; static int g_picW, g_picH;   // the window's place before the first move, for "auto"; the picture's size

static std::vector<Screen> List()
{
    std::vector<Screen> all;
    EnumDisplayMonitors(nullptr, nullptr, [](HMONITOR m, HDC, LPRECT, LPARAM out) -> BOOL {
        MONITORINFOEXA mi = {}; mi.cbSize = sizeof mi; if (!GetMonitorInfoA(m, &mi)) return TRUE;
        Screen s = {}; s.rc = mi.rcMonitor; s.primary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0; strncpy_s(s.device, mi.szDevice, _TRUNCATE);
        const char* d = strstr(mi.szDevice, "DISPLAY"); s.number = d ? atoi(d + 7) : 0;
        DEVMODEA dm = {}; dm.dmSize = sizeof dm; if (EnumDisplaySettingsA(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) s.hz = (int)dm.dmDisplayFrequency;
        reinterpret_cast<std::vector<Screen>*>(out)->push_back(s); return TRUE; }, reinterpret_cast<LPARAM>(&all));
    std::sort(all.begin(), all.end(), [](const Screen& a, const Screen& b) { return a.number < b.number; });
    // Windows can number screens past 7 (after changes of cable or driver): then they are counted from 1 instead.
    if (!all.empty() && (all.front().number < 1 || all.back().number > 7)) for (size_t i = 0; i < all.size(); ++i) all[i].number = (int)i + 1;
    if (all.size() > 7) all.resize(7);
    UINT32 np = 0, nm = 0;   // the names the screens give themselves; Wine only has "Display1" and so on, which says nothing
    if (GetDisplayConfigBufferSizes(QDC_ONLY_ACTIVE_PATHS, &np, &nm) == ERROR_SUCCESS && np) {
        std::vector<DISPLAYCONFIG_PATH_INFO> p(np); std::vector<DISPLAYCONFIG_MODE_INFO> m(nm + 1);
        if (QueryDisplayConfig(QDC_ONLY_ACTIVE_PATHS, &np, p.data(), &nm, m.data(), nullptr) == ERROR_SUCCESS) for (UINT32 i = 0; i < np; ++i) {
            DISPLAYCONFIG_SOURCE_DEVICE_NAME src = {}; src.header = { DISPLAYCONFIG_DEVICE_INFO_GET_SOURCE_NAME, sizeof src, p[i].sourceInfo.adapterId, p[i].sourceInfo.id };
            DISPLAYCONFIG_TARGET_DEVICE_NAME to = {}; to.header = { DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME, sizeof to, p[i].targetInfo.adapterId, p[i].targetInfo.id };
            if (DisplayConfigGetDeviceInfo(&src.header) != ERROR_SUCCESS || DisplayConfigGetDeviceInfo(&to.header) != ERROR_SUCCESS) continue;
            char dev[32] = "", name[64] = ""; WideCharToMultiByte(CP_ACP, 0, src.viewGdiDeviceName, -1, dev, sizeof dev, nullptr, nullptr); WideCharToMultiByte(CP_ACP, 0, to.monitorFriendlyDeviceName, -1, name, sizeof name, nullptr, nullptr);
            dev[sizeof dev - 1] = name[sizeof name - 1] = 0; if (!name[0] || !_strnicmp(name, "Display", 7)) continue;
            for (char* c = name; *c; ++c) if (*c == '|') *c = ' ';   // (the lists of a row are parted by it)
            for (Screen& s : all) if (!_stricmp(s.device, dev)) strncpy_s(s.name, name, _TRUNCATE);
        }
    }
    return all;
}

// How a menu names a screen: "2: Left, 240 Hz", or with the screen's own name "2: MAG 272Q (left)".
static std::string Label(const Screen& s, const std::vector<Screen>& all)
{
    const char* side = "Main";
    if (!s.primary) for (const Screen& p : all) if (p.primary) {
        const long dx = (s.rc.left + s.rc.right) - (p.rc.left + p.rc.right), dy = (s.rc.top + s.rc.bottom) - (p.rc.top + p.rc.bottom);
        side = labs(dx) >= labs(dy) ? (dx < 0 ? "Left" : "Right") : dy < 0 ? "Above" : "Below";
    }
    char t[40];
    if (s.name[0]) { char low[8]; strcpy_s(low, side); low[0] = (char)tolower(low[0]); sprintf_s(t, "%d: %.24s (%s)", s.number, s.name, low); }
    else if (s.hz > 1) sprintf_s(t, "%d: %s, %d Hz", s.number, side, s.hz); else sprintf_s(t, "%d: %s", s.number, side);
    return t;
}
// The menu's choices as they are now: "auto|1|2" and the names. False with fewer than two screens (there is no row then).
static bool Choices(std::string& values, std::string& names)
{
    const std::vector<Screen> all = List(); values = "auto"; names = "Auto";
    for (const Screen& s : all) { values += '|'; values += std::to_string(s.number); names += '|'; names += Label(s, all); }
    return all.size() > 1;
}

// The window's place on a screen: all of it for a borderless window (as much as the picture's shape allows), the middle for one with a title bar.
static RECT Place(const RECT& screen, const RECT& window, bool borderless, int picW, int picH)
{
    const long sw = screen.right - screen.left, sh = screen.bottom - screen.top; long w = window.right - window.left, h = window.bottom - window.top;
    if (borderless) {
        w = sw; h = sh;
        if (picW > 0 && picH > 0) {
            const double pic = (double)picW / picH, scr = (double)sw / sh;
            if (pic > scr * 1.01) h = (long)(sw / pic + 0.5); else if (pic < scr * 0.99) w = (long)(sh * pic + 0.5);   // (1366x768 and its like count as 16:9)
        }
    }
    RECT r; r.left = screen.left + (sw - w) / 2; r.top = screen.top + (sh - h) / 2; if (r.top < screen.top) r.top = screen.top; r.right = r.left + w; r.bottom = r.top + h; return r;
}

// The game reads the window's inner size every frame (Renderer::Begin) and draws its last pass and the menus at that
// size, into a picture that has kept its own: while the window is stretched it is told the picture's size instead. Its
// import of GetClientRect leads here, from the start of the renderer; the DLL's own calls are not touched.
static std::atomic<bool> g_stretched{ false };
static BOOL WINAPI Game_GetClientRect(HWND w, LPRECT rc)
{
    const BOOL ok = GetClientRect(w, rc);
    if (ok && w == g_gameWindow && g_stretched.load(std::memory_order_relaxed) && rc->right > 0 && rc->bottom > 0) { rc->right = g_picW; rc->bottom = g_picH; }
    return ok;
}
// The mouse: the window's messages carry places in the window, the game's menu pointer lives in the picture. WM_MOUSEMOVE
// is scaled on its way in (the game reads no place from any other message), and ClientToScreen, with which the game puts
// the system's pointer where its own is, on the way out.
static WNDPROC g_gameProc;
static bool Scale(double* x, double* y) { RECT rc; if (!g_stretched.load(std::memory_order_relaxed) || !GetClientRect(g_gameWindow, &rc) || rc.right <= 0 || rc.bottom <= 0) return false; *x = (double)rc.right / g_picW; *y = (double)rc.bottom / g_picH; return true; }
static LRESULT CALLBACK Proc(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    double x, y;
    if (msg == WM_MOUSEMOVE && Scale(&x, &y)) lp = MAKELPARAM((short)floor((short)LOWORD(lp) / x), (short)floor((short)HIWORD(lp) / y));
    return CallWindowProcA(g_gameProc, w, msg, wp, lp);
}
static BOOL WINAPI Game_ClientToScreen(HWND w, LPPOINT p)
{
    double x, y; if (p && w == g_gameWindow && Scale(&x, &y)) { p->x = (long)ceil(p->x * x); p->y = (long)ceil(p->y * y); }   // (ceil here, floor above: there and back gives the same place)
    return ClientToScreen(w, p);
}
static bool HookImport(const char* name, void* to)
{
    auto* base = (BYTE*)GetModuleHandleA(nullptr); auto* nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    const IMAGE_DATA_DIRECTORY& dir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT]; HMODULE user = GetModuleHandleA("user32.dll");
    void* real = user ? (void*)GetProcAddress(user, name) : nullptr; bool found = false; if (!real || !dir.VirtualAddress) return false;
    for (auto* d = (IMAGE_IMPORT_DESCRIPTOR*)(base + dir.VirtualAddress); d->Name; ++d) {
        if (_stricmp((const char*)(base + d->Name), "user32.dll")) continue;
        for (void** slot = (void**)(base + d->FirstThunk); *slot; ++slot)
            if (*slot == real) { DWORD old; if (VirtualProtect(slot, sizeof *slot, PAGE_READWRITE, &old)) { *slot = to; VirtualProtect(slot, sizeof *slot, old, &old); found = true; } }
    }
    return found;
}
static bool g_hooked;   // without it the window is not stretched but the picture grows with it, as the game does by itself
static void Keep(bool on) { on = on && g_hooked && EnvIs("F4RHI_MODE", "native"); g_stretched.store(on); N11_KeepPicture(on ? g_picW : 0, on ? g_picH : 0); }

// Puts the window where the setting says. `value`: "auto" or a number. From the start of the renderer and from the menu.
static void Apply(HWND wnd, const char* value)
{
    if (!wnd) return;
    RECT now = {}; GetWindowRect(wnd, &now); RECT to; const int want = atoi(value);
    if (want <= 0) { if (!g_moved) return; to = g_before; g_moved = false; Keep(false); Log("monitor: auto, the window has the game's own size again"); }
    else {
        const std::vector<Screen> all = List(); const Screen* s = nullptr; for (const Screen& k : all) if (k.number == want) s = &k;
        if (!s) { Log("monitor: screen %d is not connected (%d screens); the window stays where it is", want, (int)all.size()); return; }
        const bool borderless = (GetWindowLongPtrA(wnd, GWL_STYLE) & WS_CAPTION) != WS_CAPTION;
        if (!g_moved) { g_before = now; g_moved = true; }
        if (borderless) Keep(true);   // (the game sees the window's new size and asks for a picture as large as the window: it gets the size it had)
        to = Place(s->rc, now, borderless, g_picW, g_picH);
        Log("monitor: screen %s taken, %ldx%ld at %ld,%ld as the system reports it; picture %dx%d, %s", Label(*s, all).c_str(), s->rc.right - s->rc.left, s->rc.bottom - s->rc.top, s->rc.left, s->rc.top, g_picW, g_picH, borderless && g_stretched ? "stretched to it" : borderless ? "drawn as large as it" : "window centred on it");
    }
    SetWindowPos(wnd, nullptr, to.left, to.top, to.right - to.left, to.bottom - to.top, SWP_NOZORDER | SWP_NOOWNERZORDER | SWP_NOACTIVATE | (GetWindowThreadProcessId(wnd, nullptr) == GetCurrentThreadId() ? 0 : SWP_ASYNCWINDOWPOS));
    RECT is = {}; GetWindowRect(wnd, &is); Log("monitor: window now %ldx%ld at %ld,%ld", is.right - is.left, is.bottom - is.top, is.left, is.top);
}
// Before the device and the swap chain are made: the window exists by then (BSGraphics::InitWindows).
static void Start(HWND wnd, int width, int height)
{
    g_picW = width; g_picH = height; char v[32]; if (!g_gameProc && wnd) g_gameProc = (WNDPROC)SetWindowLongPtrA(wnd, GWLP_WNDPROC, (LONG_PTR)Proc);
    g_hooked = g_gameProc && HookImport("GetClientRect", (void*)Game_GetClientRect) && HookImport("ClientToScreen", (void*)Game_ClientToScreen);
    if (!g_hooked) Log("monitor: the game's window or its imports of GetClientRect and ClientToScreen could not be taken over; a screen chosen in the menu also sets the picture's size");
    if (!f4opt::Env("F4RHI_MONITOR", v, sizeof v) || atoi(v) <= 0) return;
    Apply(wnd, v);
    // The game writes the window's place to its settings file whenever it moves, so the place it starts with is the last
    // screen chosen here. "Auto", chosen later, then means the main screen.
    if (g_moved) { const long w = g_before.right - g_before.left, h = g_before.bottom - g_before.top; for (const Screen& s : List()) if (s.primary) { g_before.left = s.rc.left; g_before.top = s.rc.top; g_before.right = s.rc.left + w; g_before.bottom = s.rc.top + h; } }
}
}   // namespace monopt
