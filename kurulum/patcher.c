/*
 * Corner Cutters Türkçe Yama - arka plan yardımcısı (penceresiz).
 * Kurulum sihirbazı tarafından çağrılır:
 *   patcher.exe find      <çıktı.txt>    oyun klasörünü UTF-16 olarak dosyaya yazar
 *   patcher.exe running                  oyun açıksa 3 döner
 *   patcher.exe status    <oyun klasörü> 1 = yamasız, 2 = yamalı, 0 = tanınmadı
 *   patcher.exe install   <oyun klasörü>
 *   patcher.exe uninstall <oyun klasörü>
 * Çıkış kodları: 0 tamam, 2 klasör geçersiz, 3 oyun açık, 4 okunamadı,
 * 5 sürüm uyumsuz, 6 yazılamadı, 7 yedek alınamadı, 8 yedek yok, 9 bulunamadı
 */
#define WIN32_LEAN_AND_MEAN
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <wchar.h>
#include "payload.h"

#define GAME_FOLDER L"Corner Cutters"
#define DATA_FOLDER L"Corner Cutters_Data"
#define GAME_EXE    L"Corner Cutters.exe"

#include "helpers.inc"
#include "core.h"

static wchar_t RES[MAX_PATH * 2], GGM[MAX_PATH * 2], META[MAX_PATH * 2];
static wchar_t RES_BAK[MAX_PATH * 2], META_BAK[MAX_PATH * 2];

static void set_paths(const wchar_t *game) {
    _snwprintf(RES,  MAX_PATH * 2, L"%ls\\" DATA_FOLDER L"\\resources.assets", game);
    _snwprintf(GGM,  MAX_PATH * 2, L"%ls\\" DATA_FOLDER L"\\globalgamemanagers", game);
    _snwprintf(META, MAX_PATH * 2, L"%ls\\" DATA_FOLDER L"\\il2cpp_data\\Metadata\\global-metadata.dat", game);
    _snwprintf(RES_BAK,  MAX_PATH * 2, L"%ls.bak", RES);
    _snwprintf(META_BAK, MAX_PATH * 2, L"%ls.bak", META);
}

static int meta_state(void) {
    buf_t mt; int st = 0;
    if (read_file(META, &mt)) { st = meta_patch(&mt, 0); free(mt.p); }
    return st;
}

static int cmd_install(void) {
    buf_t ra, gg, mt;
    if (!read_file(RES, &ra) || !read_file(GGM, &gg) || !read_file(META, &mt)) return 4;
    unsigned char *nb = NULL; size_t total = 0;
    int matched = build_resources(&ra, &gg, &nb, &total);
    if (matched <= 0) return 5;
    int ms = meta_patch(&mt, 0);
    if (ms != 2) {                       /* orijinal hâl: yedekle */
        if (!CopyFileW(RES, RES_BAK, FALSE) || !CopyFileW(META, META_BAK, FALSE)) return 7;
    }
    if (!write_file_atomic(RES, nb, total)) return 6;
    if (ms == 1) {
        meta_patch(&mt, 1);
        if (!write_file_atomic(META, mt.p, mt.n)) return 6;
    }
    return 0;
}

static int cmd_uninstall(void) {
    int st = meta_state();
    int have = file_exists(RES_BAK) && file_exists(META_BAK);
    if (st == 2) {                       /* yamalı: yedeği geri koy */
        if (!have) return 8;
        if (!CopyFileW(RES_BAK, RES, FALSE) || !CopyFileW(META_BAK, META, FALSE)) return 6;
    }
    /* yamasızsa (ör. Steam güncelledi) eski yedeği geri koyma, sadece sil */
    DeleteFileW(RES_BAK);
    DeleteFileW(META_BAK);
    return 0;
}

static int cmd_find(const wchar_t *outfile) {
    wchar_t game[MAX_PATH * 2] = {0};
    if (!find_game(game)) return 9;
    HANDLE h = CreateFileW(outfile, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 6;
    DWORD w; WCHAR bom = 0xFEFF;
    WriteFile(h, &bom, 2, &w, NULL);
    WriteFile(h, game, (DWORD)(wcslen(game) * 2), &w, NULL);
    CloseHandle(h);
    return 0;
}

int WINAPI wWinMain(HINSTANCE hi, HINSTANCE hp, PWSTR cl, int sh) {
    (void)hi; (void)hp; (void)cl; (void)sh;
    int argc = 0;
    wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv || argc < 2) return 1;
    const wchar_t *cmd = argv[1];

    if (!_wcsicmp(cmd, L"running")) return game_running() ? 3 : 0;
    if (!_wcsicmp(cmd, L"find")) return argc >= 3 ? cmd_find(argv[2]) : 1;
    if (argc < 3) return 1;

    wchar_t game[MAX_PATH * 2];
    wcsncpy(game, argv[2], MAX_PATH * 2 - 1); game[MAX_PATH * 2 - 1] = 0;
    size_t L = wcslen(game);
    while (L && (game[L-1] == L'\\' || game[L-1] == L'/')) game[--L] = 0;
    if (!is_game_dir(game)) return 2;
    set_paths(game);

    if (!_wcsicmp(cmd, L"status")) return meta_state();
    if (game_running()) return 3;
    if (!_wcsicmp(cmd, L"install"))   return cmd_install();
    if (!_wcsicmp(cmd, L"uninstall")) return cmd_uninstall();
    return 1;
}
