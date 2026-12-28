// F4RHI_OPTIONS_MENU=1 (off by default): the first step of our own options panel (docs/port/CHANGES.md 3.13; dev notes options_menu.md, route B).
// WRITTEN AND COMPILED, NEVER RUN IN THE GAME.
//
// A small always-on-top window above the game's, drawn with GDI on its own thread, fed by the settings store's
// exports. It never takes the focus (WS_EX_NOACTIVATE) and reads the keys with GetAsyncKeyState, so the game keeps
// running and also sees the same key presses: open it from the pause menu.
//   F10            open / close (only while the game's window is the foreground window)
//   up / down      choose a row            left / right   change the value
// Known limits: a separate window, so borderless only (not exclusive full screen), absent from screenshots, and
// untested above an HDR swap chain; no mouse, no gamepad; inert under F4RHI_BACKGROUND=1 (KeyDownState answers 0).

#pragma comment(lib, "gdi32.lib")   // the panel's text; the only use of GDI in the DLL

namespace optmenu {
struct State { HWND wnd = nullptr; bool open = false; int row = 0; char status[160] = ""; HFONT font = nullptr; int fontPx = 0; };
static State m;

static const char* ChoiceLabel(const F4RhiOptionInfo& in, const char* value, char* out, size_t size)
{
    const char* c = in.choices; const char* l = in.choiceLabels;
    while (c && *c && l && *l) {
        const char* cb = strchr(c, '|'); const char* lb = strchr(l, '|'); const size_t cn = cb ? (size_t)(cb - c) : strlen(c), ln = lb ? (size_t)(lb - l) : strlen(l);
        if (strlen(value) == cn && !_strnicmp(c, value, cn)) { strncpy_s(out, size, l, ln < size - 1 ? ln : size - 1); return out; }
        c = cb ? cb + 1 : nullptr; l = lb ? lb + 1 : nullptr;
    }
    return value;
}

// The value one step to the left (-1) or right (+1) of the current one; false at the end of the range.
static bool Step(const F4RhiOptionInfo& in, const char* now, int dir, char* out, size_t size)
{
    if (in.type == f4opt::TOGGLE) { const bool on = !strcmp(now, "1"); if ((dir > 0) == on) return false; strcpy_s(out, size, on ? "0" : "1"); return true; }
    if (in.type == f4opt::CHOICE) {
        int count = 0, at = -1; const char* starts[16]; size_t lens[16];
        for (const char* c = in.offered && in.offered[0] ? in.offered : in.choices; c && *c && count < 16; ) { const char* b = strchr(c, '|'); starts[count] = c; lens[count] = b ? (size_t)(b - c) : strlen(c); if (strlen(now) == lens[count] && !_strnicmp(c, now, lens[count])) at = count; ++count; c = b ? b + 1 : nullptr; }
        const int to = at < 0 ? 0 : at + dir; if (to < 0 || to >= count || to == at) return false;
        strncpy_s(out, size, starts[to], lens[to]); return true;
    }
    const double step = in.step > 0 ? in.step : 1; double v = (now[0] ? atof(now) : in.min) + dir * step;
    if (v < in.min) v = in.min; if (v > in.max) v = in.max; if (now[0] && v == atof(now)) return false;
    sprintf_s(out, size, "%.6g", v); return true;
}

// The whole panel into a device context (the window's, or a memory one in rhi\options\test\menu_test.cpp).
static void Draw(HDC dc, RECT rc)
{
    HBRUSH back = CreateSolidBrush(RGB(12, 16, 12)); FillRect(dc, &rc, back); DeleteObject(back);
    SetBkMode(dc, TRANSPARENT); HGDIOBJ old = SelectObject(dc, m.font);
    const int line = m.fontPx + m.fontPx / 6, pad = m.fontPx; int y = pad / 2; const int mid = rc.right * 58 / 100;
    SetTextColor(dc, RGB(120, 255, 140)); const char* title = "f4rhi options    F10 close    up / down choose    left / right change"; TextOutA(dc, pad, y, title, (int)strlen(title)); y += line + line / 3;
    const int count = f4opt::Count(); const char* group = ""; const char* about = "";
    for (int i = 0; i < count; ++i) {
        F4RhiOptionInfo in = {}; in.size = sizeof in; if (!f4opt::Info(i, &in)) continue;
        if (in.offered && !in.offered[0]) continue;   // not offered in menus
        if (strcmp(group, in.group)) { group = in.group; SetTextColor(dc, RGB(120, 255, 140)); TextOutA(dc, pad, y, group, (int)strlen(group)); y += line; }
        char v[f4opt::VALUE]; f4opt::Get(i, v, sizeof v); char name[64]; char text[160];
        const char* shown = in.type == f4opt::TOGGLE ? (!strcmp(v, "1") ? "On" : "Off") : in.type == f4opt::CHOICE ? ChoiceLabel(in, v, name, sizeof name) : v[0] ? v : "(not set)";
        sprintf_s(text, "%s%s", shown, in.pending ? "   (after restart)" : in.source == f4opt::SRC_ENV ? "   (environment)" : in.cls == f4opt::RESTART ? "   [restart]" : "");
        if (i == m.row) { RECT sel = { pad / 2, y, rc.right - pad / 2, y + line }; HBRUSH b = CreateSolidBrush(RGB(30, 70, 36)); FillRect(dc, &sel, b); DeleteObject(b); about = in.description; }
        SetTextColor(dc, i == m.row ? RGB(230, 255, 230) : RGB(170, 210, 170));
        TextOutA(dc, pad * 2, y, in.label, (int)strlen(in.label)); TextOutA(dc, mid, y, text, (int)strlen(text)); y += line;
    }
    y += line / 3; SetTextColor(dc, RGB(200, 230, 200)); RECT box = { pad, y, rc.right - pad, y + line * 2 }; DrawTextA(dc, about, -1, &box, DT_WORDBREAK | DT_NOPREFIX); y += line * 2;
    SetTextColor(dc, RGB(255, 220, 120)); TextOutA(dc, pad, y, m.status, (int)strlen(m.status));
    SelectObject(dc, old);
}
static void Paint(HWND wnd) { PAINTSTRUCT ps; HDC dc = BeginPaint(wnd, &ps); RECT rc; GetClientRect(wnd, &rc); Draw(dc, rc); EndPaint(wnd, &ps); }
static void FontFor(int px) { if (px != m.fontPx) { if (m.font) DeleteObject(m.font); m.font = CreateFontA(-px, 0, 0, 0, FW_NORMAL, 0, 0, 0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas"); m.fontPx = px; } }
static int OfferedCount() { const f4opt::Table& t = f4opt::T(); int n = 0; for (int i = 0; i < t.count; ++i) n += !t.o[i].offer || t.o[i].offer[0]; return n; }
static void SizeFor(int px, int* w, int* h) { const int line = px + px / 6, rows = OfferedCount() + 9 /* group headings */ + 5; *w = px * 52; *h = rows * line + px; }

static LRESULT CALLBACK Proc(HWND wnd, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == WM_PAINT) { Paint(wnd); return 0; }
    if (msg == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcA(wnd, msg, wp, lp);
}

// Sized and placed over the game's window each time it opens (the font follows the window's height: 4K gets 30 px).
static void Place()
{
    RECT g; if (!g_gameWindow || !GetClientRect(g_gameWindow, &g)) return; POINT o = { 0, 0 }; ClientToScreen(g_gameWindow, &o);
    const int px = g.bottom / 72 < 14 ? 14 : g.bottom / 72;
    int w, h; FontFor(px); SizeFor(px, &w, &h);
    SetWindowPos(m.wnd, HWND_TOPMOST, o.x + (g.right - w) / 2, o.y + (g.bottom - h) / 2 > o.y ? o.y + (g.bottom - h) / 2 : o.y, w, h, SWP_NOACTIVATE);
}

static DWORD WINAPI Thread(void*)
{
    WNDCLASSA wc = {}; wc.lpfnWndProc = Proc; wc.hInstance = GetModuleHandleA(nullptr); wc.lpszClassName = "F4RhiOptionsPanel"; wc.hCursor = LoadCursorA(nullptr, MAKEINTRESOURCEA(32512));
    if (!RegisterClassA(&wc)) { Log("options menu: the panel's window class could not be registered (error %lu); no menu", GetLastError()); return 0; }
    m.wnd = CreateWindowExA(WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_LAYERED, wc.lpszClassName, "f4rhi options", WS_POPUP, 0, 0, 100, 100, nullptr, nullptr, wc.hInstance, nullptr);
    if (!m.wnd) { Log("options menu: the panel's window could not be made (error %lu); no menu", GetLastError()); return 0; }
    SetLayeredWindowAttributes(m.wnd, 0, 236, LWA_ALPHA);
    Log("options menu: ready (F4RHI_OPTIONS_MENU=1): F10 opens the panel while the game's window is in front");
    bool was[5] = {}; const int keys[5] = { VK_F10, VK_UP, VK_DOWN, VK_LEFT, VK_RIGHT }; DWORD heldSince[5] = {}, lastRepeat[5] = {};
    for (;;) {
        MSG msg; while (PeekMessageA(&msg, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
        Sleep(m.open ? 16 : 50);
        const bool front = g_gameWindow && GetForegroundWindow() == g_gameWindow; const DWORD now = GetTickCount();
        bool hit[5];
        for (int k = 0; k < 5; ++k) {
            const bool down = front && (KeyDownState(keys[k]) & 0x8000) != 0; hit[k] = down && !was[k];
            if (hit[k]) heldSince[k] = lastRepeat[k] = now;
            else if (down && k >= 3 && now - heldSince[k] > 450 && now - lastRepeat[k] > 70) { hit[k] = true; lastRepeat[k] = now; }   // left / right repeat while held (sliders)
            was[k] = down;
        }
        if (hit[0]) { m.open = !m.open; if (m.open) { Place(); ShowWindow(m.wnd, SW_SHOWNOACTIVATE); InvalidateRect(m.wnd, nullptr, FALSE); } else ShowWindow(m.wnd, SW_HIDE); Log("options menu: %s", m.open ? "opened" : "closed"); }
        if (!m.open) continue;
        if (!front && !IsIconic(g_gameWindow) && GetForegroundWindow() != m.wnd) { /* another program is in front: stay as we are, without reading keys */ }
        const int count = f4opt::Count(); bool redraw = false;
        auto offered = [](int i) { const char* o = f4opt::T().o[i].offer; return !o || o[0]; };
        if (hit[1]) { for (int i = m.row - 1; i >= 0; --i) if (offered(i)) { m.row = i; redraw = true; break; } }
        if (hit[2]) { for (int i = m.row + 1; i < count; ++i) if (offered(i)) { m.row = i; redraw = true; break; } }
        if (hit[3] || hit[4]) {
            F4RhiOptionInfo in = {}; in.size = sizeof in; char v[f4opt::VALUE], to[f4opt::VALUE];
            if (f4opt::Info(m.row, &in) && f4opt::Get(m.row, v, sizeof v) && Step(in, v, hit[4] ? 1 : -1, to, sizeof to)) {
                const int r = F4RHI_OptionSet(m.row, to);
                sprintf_s(m.status, "%s = %s: %s%s%s", in.name, to, !r ? "refused" : (r & 3) == 1 ? "applied" : "saved; in effect after a restart", r & 4 ? "; the launcher's environment variable overrides it at the next start" : "", r & 8 ? "; NOT saved (f4rhi.ini could not be written)" : "");
                redraw = true;
            }
        }
        if (redraw) InvalidateRect(m.wnd, nullptr, FALSE);
    }
}
}   // namespace optmenu

// Called once, from the first present (OptionsLog).
static void OptionsMenuStart()
{
    if (!EnvIs("F4RHI_OPTIONS_MENU", "1")) return;
    HANDLE t = CreateThread(nullptr, 0, optmenu::Thread, nullptr, 0, nullptr);
    if (t) CloseHandle(t); else Log("options menu: its thread could not be started (error %lu)", GetLastError());
}
