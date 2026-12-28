// Install.exe of the release package: patches the player's own Fallout4.exe (1.10.163) and copies the module's files.
//   Install.exe [game folder]            install or update          Install.exe /uninstall [game folder]
//   /quiet: no question and no "press Enter". Exit code 0 when it worked.
// The patch (files\fallout4.patch, made by make_release.py) holds only the bytes that are new; the rest is taken from the player's own file.
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>
#include <string>
#include <vector>
typedef std::wstring W; typedef std::vector<unsigned char> Bytes;
static bool quiet = false;
static const wchar_t* kFiles[] = { L"f4rhi.dll", L"amd_fidelityfx_loader_dx12.dll", L"amd_fidelityfx_upscaler_dx12.dll", L"amd_fidelityfx_denoiser_dx12.dll" };
static int End(int code) { if (!quiet) { printf("\nPress Enter to close."); getchar(); } return code; }
static bool Exists(const W& p) { DWORD a = GetFileAttributesW(p.c_str()); return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY); }
static bool Read(const W& p, Bytes& b) {
    HANDLE h = CreateFileW(p.c_str(), GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0); if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER n; bool ok = GetFileSizeEx(h, &n) && n.QuadPart < 0x20000000; DWORD got = 0;
    if (ok) { b.resize((size_t)n.QuadPart); ok = b.empty() || (ReadFile(h, b.data(), (DWORD)b.size(), &got, 0) && got == b.size()); }
    CloseHandle(h); return ok;
}
static bool Write(const W& p, const Bytes& b) {
    HANDLE h = CreateFileW(p.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, 0, 0); if (h == INVALID_HANDLE_VALUE) return false;
    DWORD put = 0; bool ok = WriteFile(h, b.data(), (DWORD)b.size(), &put, 0) && put == b.size() && FlushFileBuffers(h); CloseHandle(h);
    if (!ok) DeleteFileW(p.c_str()); return ok;
}
static Bytes Sha(const Bytes& b) {
    Bytes r(32); HCRYPTPROV p = 0; HCRYPTHASH h = 0; DWORD n = 32; bool ok = CryptAcquireContextW(&p, 0, 0, PROV_RSA_AES, CRYPT_VERIFYCONTEXT) && CryptCreateHash(p, CALG_SHA_256, 0, 0, &h)
        && CryptHashData(h, b.data(), (DWORD)b.size(), 0) && CryptGetHashParam(h, HP_HASHVAL, r.data(), &n, 0);
    if (h) CryptDestroyHash(h); if (p) CryptReleaseContext(p, 0); if (!ok) r.clear(); return r;
}
static unsigned U32(const Bytes& b, size_t o) { unsigned v; memcpy(&v, &b[o], 4); return v; }
static W Reg(const wchar_t* key, const wchar_t* name) {
    wchar_t v[1024]; DWORD n = sizeof v; return RegGetValueW(HKEY_LOCAL_MACHINE, key, name, RRF_RT_REG_SZ | RRF_SUBKEY_WOW6432KEY, 0, v, &n) == ERROR_SUCCESS ? W(v) : W();
}
static W Clean(W s) { while (!s.empty() && wcschr(L" \"\r\n\\/", s.back())) s.pop_back(); while (!s.empty() && (s[0] == L' ' || s[0] == L'"')) s.erase(0, 1); return s; }
static bool Game(const W& d) { return !d.empty() && Exists(d + L"\\Fallout4.exe"); }
int wmain(int argc, wchar_t** argv) {
    bool remove = false; W dir; wchar_t self[MAX_PATH * 4]; GetModuleFileNameW(0, self, MAX_PATH * 4); W here = self; here.resize(here.find_last_of(L'\\'));
    for (int i = 1; i < argc; i++) if (!_wcsicmp(argv[i], L"/uninstall")) remove = true; else if (!_wcsicmp(argv[i], L"/quiet")) quiet = true; else dir = Clean(argv[i]);
    printf("Fallout 4 RT for AMD cards: %s\n\n", remove ? "uninstall" : "install");
    if (dir.empty()) {
        const W tries[] = { here, here.substr(0, here.find_last_of(L'\\')), Clean(Reg(L"SOFTWARE\\GOG.com\\Games\\1998527297", L"path")), Clean(Reg(L"SOFTWARE\\Bethesda Softworks\\Fallout4", L"installed path")) };
        for (const W& t : tries) if (Game(t)) { dir = t; break; }
        if (!quiet) {
            if (!dir.empty()) printf("Found the game in:\n  %ls\nPress Enter to use it, or type another folder: ", dir.c_str()); else printf("Type or paste the folder that has Fallout4.exe in it: ");
            wchar_t in[1024]; if (fgetws(in, 1024, stdin)) { W s = Clean(in); if (!s.empty()) dir = s; }
        }
    }
    if (!Game(dir)) { printf("There is no Fallout4.exe in that folder. Nothing was changed.\n"); return End(2); }
    const W exe = dir + L"\\Fallout4.exe", orig = dir + L"\\Fallout4_original.exe", tmp = dir + L"\\Fallout4.exe.new"; Bytes p, cur, old;
    if (!Read(here + L"\\files\\fallout4.patch", p) || p.size() < 84 || memcmp(p.data(), "F4RTPAT2", 8)) { printf("files\\fallout4.patch is missing. Unpack the whole zip first, then run Install.exe again.\n"); return End(2); }
    const unsigned oldSize = U32(p, 8), newSize = U32(p, 12), count = U32(p, 80); const Bytes shaOld(p.begin() + 16, p.begin() + 48), shaNew(p.begin() + 48, p.begin() + 80);
    if (!Read(exe, cur)) { printf("Fallout4.exe could not be read. Is the game running? Nothing was changed.\n"); return End(2); }
    const Bytes shaCur = Sha(cur); if (shaCur.empty()) { printf("Windows could not check the file. Nothing was changed.\n"); return End(2); }
    const bool curIsOrig = shaCur == shaOld, haveOrig = Read(orig, old) && Sha(old) == shaOld;
    if (remove) {
        if (!curIsOrig) {
            if (!haveOrig) { printf("Fallout4_original.exe is missing or is not the original 1.10.163 file, so it was not put back.\nNothing was changed. Reinstall or repair the game to get the original exe.\n"); return End(3); }
            if (!MoveFileExW(orig.c_str(), exe.c_str(), MOVEFILE_REPLACE_EXISTING)) { printf("Fallout4.exe could not be replaced. Close the game and try again (or run this as administrator).\n"); return End(3); }
        }
        for (const wchar_t* f : kFiles) {
            const W t = dir + L"\\" + f, b = t + L".before-f4rt"; if (Exists(t) && !DeleteFileW(t.c_str())) { printf("%ls could not be deleted.\n", f); return End(3); }
            if (Exists(b)) MoveFileW(b.c_str(), t.c_str());
        }
        printf("Done: the original Fallout4.exe is back. Saves were not touched.\n"); return End(0);
    }
    if (shaCur != shaNew) {
        const Bytes* src = curIsOrig ? &cur : haveOrig ? &old : 0;
        if (!src) {
            printf("This Fallout4.exe is not the one this package is for. Nothing was changed.\n\nIt needs the GOG version of Fallout 4 1.10.163, unmodified (65,319,936 bytes).\n"
                "Steam's exe and newer game versions do not work.\n"); return End(4);
        }
        Bytes out(*src); if (out.size() != oldSize) return End(4); out.resize(newSize); size_t at = 84 + (size_t)count * 12; bool ok = at <= p.size();
        for (unsigned i = 0; ok && i < count; i++) {
            const size_t o = U32(p, 84 + (size_t)i * 12), n = U32(p, 88 + (size_t)i * 12), s = U32(p, 92 + (size_t)i * 12); const bool fresh = s == 0xFFFFFFFF;
            ok = o + n <= out.size() && (fresh ? at + n <= p.size() : s + n <= src->size()); if (ok) memcpy(&out[o], fresh ? &p[at] : &(*src)[s], n); if (fresh) at += n;
        }
        if (!ok || Sha(out) != shaNew) { printf("The patch did not give the expected file. Nothing was changed. Download the package again.\n"); return End(5); }
        if (!haveOrig && Exists(orig)) { printf("There is a Fallout4_original.exe that is not the original 1.10.163 file. Rename it and try again. Nothing was changed.\n"); return End(5); }
        if (!Write(tmp, out)) { printf("The game folder could not be written to. Is the disk full? If it is under Program Files, right-click Install.exe\nand choose \"Run as administrator\". Nothing was changed.\n"); return End(6); }
        if (!haveOrig && !CopyFileW(exe.c_str(), orig.c_str(), TRUE)) { DeleteFileW(tmp.c_str()); printf("The backup could not be made. Nothing was changed.\n"); return End(6); }
        if (!MoveFileExW(tmp.c_str(), exe.c_str(), MOVEFILE_REPLACE_EXISTING)) { DeleteFileW(tmp.c_str()); printf("Fallout4.exe could not be replaced. Close the game and try again.\n"); return End(6); }
    }
    for (const wchar_t* f : kFiles) {
        const W s = here + L"\\files\\" + f, t = dir + L"\\" + f, b = t + L".before-f4rt"; Bytes x, y; if (!Read(s, x)) { printf("files\\%ls is missing from the package.\n", f); return End(7); }
        if (Read(t, y) && y == x) continue;
        if (curIsOrig && Exists(t) && !Exists(b)) CopyFileW(t.c_str(), b.c_str(), TRUE);
        if (!Write(t, x)) { printf("%ls could not be written. Close the game and run Install.exe again.\n", f); return End(7); }
    }
    printf("Done. Your original exe is kept as Fallout4_original.exe.\nStart the game as usual. Settings are in the game under Settings > Display.\n"); return End(0);
}
