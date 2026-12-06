/* ---------- dosya yardımcıları ---------- */
typedef struct { unsigned char *p; size_t n; } buf_t;

static int file_exists(const wchar_t *path) {
    DWORD a = GetFileAttributesW(path);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
static int read_file(const wchar_t *path, buf_t *b) {
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    LARGE_INTEGER sz;
    if (!GetFileSizeEx(h, &sz) || sz.QuadPart > 0x7fffffff) { CloseHandle(h); return 0; }
    b->n = (size_t)sz.QuadPart;
    b->p = (unsigned char *)malloc(b->n + 1);
    if (!b->p) { CloseHandle(h); return 0; }
    size_t got = 0;
    while (got < b->n) {
        DWORD r = 0, want = (DWORD)((b->n - got) > (1u << 24) ? (1u << 24) : (b->n - got));
        if (!ReadFile(h, b->p + got, want, &r, NULL) || r == 0) { CloseHandle(h); free(b->p); return 0; }
        got += r;
    }
    CloseHandle(h);
    return 1;
}
/* geçici dosyaya yazıp yerine taşır */
static int write_file_atomic(const wchar_t *path, const unsigned char *p, size_t n) {
    wchar_t tmp[MAX_PATH * 2];
    _snwprintf(tmp, MAX_PATH * 2, L"%ls.trtmp", path);
    HANDLE h = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;
    size_t done = 0;
    while (done < n) {
        DWORD w = 0, want = (DWORD)((n - done) > (1u << 24) ? (1u << 24) : (n - done));
        if (!WriteFile(h, p + done, want, &w, NULL) || w == 0) { CloseHandle(h); DeleteFileW(tmp); return 0; }
        done += w;
    }
    FlushFileBuffers(h);
    CloseHandle(h);
    if (!MoveFileExW(tmp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) { DeleteFileW(tmp); return 0; }
    return 1;
}

/* ---------- oyunu bulma ---------- */
static int is_game_dir(const wchar_t *dir) {
    wchar_t p[MAX_PATH * 2];
    _snwprintf(p, MAX_PATH * 2, L"%ls\\" DATA_FOLDER L"\\resources.assets", dir);
    if (!file_exists(p)) return 0;
    _snwprintf(p, MAX_PATH * 2, L"%ls\\" DATA_FOLDER L"\\il2cpp_data\\Metadata\\global-metadata.dat", dir);
    return file_exists(p);
}
static int try_lib(const wchar_t *lib, wchar_t *res) {
    wchar_t p[MAX_PATH * 2];
    _snwprintf(p, MAX_PATH * 2, L"%ls\\steamapps\\common\\" GAME_FOLDER, lib);
    for (wchar_t *c = p; *c; c++) if (*c == L'/') *c = L'\\';
    if (is_game_dir(p)) { wcscpy(res, p); return 1; }
    return 0;
}
static int steam_root(HKEY root, const wchar_t *key, const wchar_t *val, wchar_t *outp) {
    DWORD sz = MAX_PATH * 2 * sizeof(wchar_t);
    return RegGetValueW(root, key, val, RRF_RT_REG_SZ, NULL, outp, &sz) == ERROR_SUCCESS;
}
/* libraryfolders.vdf içindeki "path" girdilerini dener */
static int scan_vdf(const wchar_t *steam, wchar_t *res) {
    wchar_t p[MAX_PATH * 2];
    _snwprintf(p, MAX_PATH * 2, L"%ls\\steamapps\\libraryfolders.vdf", steam);
    buf_t b;
    if (!read_file(p, &b)) return 0;
    b.p[b.n] = 0;
    char *s = (char *)b.p;
    int found = 0;
    while (!found && (s = strstr(s, "\"path\"")) != NULL) {
        s += 6;
        char *q = strchr(s, '"'); if (!q) break;
        q++;
        char val[1024]; int k = 0;
        while (*q && *q != '"' && k < 1023) {
            if (q[0] == '\\' && q[1] == '\\') { val[k++] = '\\'; q += 2; }
            else val[k++] = *q++;
        }
        val[k] = 0;
        wchar_t w[MAX_PATH * 2];
        if (MultiByteToWideChar(CP_UTF8, 0, val, -1, w, MAX_PATH * 2) > 0)
            found = try_lib(w, res);
        s = q;
    }
    free(b.p);
    return found;
}
static int find_game(wchar_t *res) {
    wchar_t p[MAX_PATH * 2];
    /* 1) exe oyun klasöründe (ya da alt klasöründe) mi? */
    if (GetModuleFileNameW(NULL, p, MAX_PATH * 2)) {
        for (int up = 0; up < 3; up++) {
            wchar_t *sl = wcsrchr(p, L'\\'); if (!sl) break;
            *sl = 0;
            if (is_game_dir(p)) { wcscpy(res, p); return 1; }
        }
    }
    /* 2) Steam kayıt defteri + kütüphaneler */
    const struct { HKEY r; const wchar_t *k, *v; } keys[] = {
        { HKEY_CURRENT_USER,  L"Software\\Valve\\Steam", L"SteamPath" },
        { HKEY_LOCAL_MACHINE, L"SOFTWARE\\WOW6432Node\\Valve\\Steam", L"InstallPath" },
        { HKEY_LOCAL_MACHINE, L"SOFTWARE\\Valve\\Steam", L"InstallPath" },
    };
    for (int i = 0; i < 3; i++) {
        if (steam_root(keys[i].r, keys[i].k, keys[i].v, p)) {
            for (wchar_t *c = p; *c; c++) if (*c == L'/') *c = L'\\';
            if (try_lib(p, res)) return 1;
            if (scan_vdf(p, res)) return 1;
        }
    }
    /* 3) sık kullanılan klasörler, tüm sürücülerde */
    const wchar_t *common[] = { L"Steam", L"SteamLibrary", L"Games\\Steam", L"Games\\SteamLibrary",
                                L"Program Files (x86)\\Steam", L"Program Files\\Steam", L"Oyunlar\\Steam" };
    DWORD drives = GetLogicalDrives();
    for (int d = 2; d < 26; d++) {
        if (!(drives & (1u << d))) continue;
        for (int i = 0; i < (int)(sizeof common / sizeof *common); i++) {
            _snwprintf(p, MAX_PATH * 2, L"%c:\\%ls", L'A' + d, common[i]);
            if (try_lib(p, res)) return 1;
        }
    }
    return 0;
}
static int game_running(void) {
    HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (s == INVALID_HANDLE_VALUE) return 0;
    PROCESSENTRY32W e; e.dwSize = sizeof e;
    int r = 0;
    if (Process32FirstW(s, &e)) do { if (!_wcsicmp(e.szExeFile, GAME_EXE)) { r = 1; break; } } while (Process32NextW(s, &e));
    CloseHandle(s);
    return r;
}

