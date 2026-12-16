/* GitHub redirects /releases/latest to the stable tag. Resolve only our exact
 * versioned artifact and its SHA256SUMS.txt entry, as produced by pack.bat.
 * WinHTTP is loaded on demand and uses the system proxy settings. */
#include "update.h"
#include <winhttp.h>

#ifndef WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY
#define WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY 4
#endif

typedef HINTERNET(WINAPI *PFN_Open)(LPCWSTR, DWORD, LPCWSTR, LPCWSTR, DWORD);
typedef HINTERNET(WINAPI *PFN_Connect)(HINTERNET, LPCWSTR, INTERNET_PORT, DWORD);
typedef HINTERNET(WINAPI *PFN_OpenRequest)(HINTERNET, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR *, DWORD);
typedef BOOL(WINAPI *PFN_SetOption)(HINTERNET, DWORD, LPVOID, DWORD);
typedef BOOL(WINAPI *PFN_SetTimeouts)(HINTERNET, int, int, int, int);
typedef BOOL(WINAPI *PFN_Send)(HINTERNET, LPCWSTR, DWORD, LPVOID, DWORD, DWORD, DWORD_PTR);
typedef BOOL(WINAPI *PFN_Receive)(HINTERNET, LPVOID);
typedef BOOL(WINAPI *PFN_QueryHeaders)(HINTERNET, DWORD, LPCWSTR, LPVOID, LPDWORD, LPDWORD);
typedef BOOL(WINAPI *PFN_ReadData)(HINTERNET, LPVOID, DWORD, LPDWORD);
typedef BOOL(WINAPI *PFN_Close)(HINTERNET);

static struct {
    PFN_Open open;
    PFN_Connect connect;
    PFN_OpenRequest request;
    PFN_SetOption set_option;
    PFN_SetTimeouts timeouts;
    PFN_Send send;
    PFN_Receive receive;
    PFN_QueryHeaders headers;
    PFN_ReadData read;
    PFN_Close close;
} WH;

static bool wh_load(void)
{
    if (WH.close)
        return true;
    /* from System32: by name alone the program's folder is searched first */
    HMODULE h = LoadLibraryExW(L"winhttp.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!h)
        return false;
#define GET(field, name) WH.field = (void *)GetProcAddress(h, name)
    GET(open, "WinHttpOpen");
    GET(connect, "WinHttpConnect");
    GET(request, "WinHttpOpenRequest");
    GET(set_option, "WinHttpSetOption");
    GET(timeouts, "WinHttpSetTimeouts");
    GET(send, "WinHttpSendRequest");
    GET(receive, "WinHttpReceiveResponse");
    GET(headers, "WinHttpQueryHeaders");
    GET(read, "WinHttpReadData");
#undef GET
    PFN_Close close = (PFN_Close)(void *)GetProcAddress(h, "WinHttpCloseHandle");
    if (!WH.open || !WH.connect || !WH.request || !WH.set_option || !WH.timeouts || !WH.send || !WH.receive ||
        !WH.headers || !WH.read || !close)
        return false;
    WH.close = close;
    return true;
}

typedef struct {
    HINTERNET s, c, r;
} Http;

static void http_close(Http *h)
{
    if (h->r) WH.close(h->r);
    if (h->c) WH.close(h->c);
    if (h->s) WH.close(h->s);
    memset(h, 0, sizeof *h);
}

/* headers: more request headers, each ending in CR LF, or NULL */
static bool http_get(Http *h, const WCHAR *host, const WCHAR *path, const WCHAR *headers, bool follow, DWORD *status)
{
    memset(h, 0, sizeof *h);
    *status = 0;
    const WCHAR *ua = L"snipz/" SNIPZ_VERSION;
    h->s = WH.open(ua, WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!h->s) /* before Windows 8.1 */
        h->s = WH.open(ua, WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!h->s)
        return false;
    WH.timeouts(h->s, 8000, 8000, 15000, 15000);
    h->c = WH.connect(h->s, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (h->c)
        h->r = WH.request(h->c, L"GET", path, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!h->r)
        return false;
    if (!follow) {
        DWORD f = WINHTTP_DISABLE_REDIRECTS;
        WH.set_option(h->r, WINHTTP_OPTION_DISABLE_FEATURE, &f, sizeof f);
    }
    if (!WH.send(h->r, headers, headers ? (DWORD)-1 : 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || !WH.receive(h->r, NULL))
        return false;
    DWORD sz = sizeof *status;
    return WH.headers(h->r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, status,
                      &sz, WINHTTP_NO_HEADER_INDEX) != 0;
}

/* ---- versions ------------------------------------------------------------------- */

static void version_parse(const WCHAR *s, int v[3])
{
    v[0] = v[1] = v[2] = 0;
    if (*s == L'v' || *s == L'V')
        s++;
    for (int i = 0; i < 3; i++) {
        while (*s >= L'0' && *s <= L'9' && v[i] < 100000)
            v[i] = v[i] * 10 + (*s++ - L'0');
        if (*s != L'.')
            break;
        s++;
    }
}

int version_cmp(const WCHAR *a, const WCHAR *b)
{
    int x[3], y[3];
    version_parse(a, x);
    version_parse(b, y);
    for (int i = 0; i < 3; i++)
        if (x[i] != y[i])
            return x[i] < y[i] ? -1 : 1;
    return 0;
}

static bool release_tag(const WCHAR *s)
{
    if (!s || s[0] != L'v' || lstrlenW(s) != 14)
        return false;
    for (int i = 1; i < 14; ++i)
        if ((i == 3 || i == 8) ? s[i] != L'.' : (s[i] < L'0' || s[i] > L'9'))
            return false;
    int month = (s[4] - '0') * 10 + s[5] - '0', day = (s[6] - '0') * 10 + s[7] - '0';
    int seconds = 0;
    for (int i = 9; i < 14; i++)
        seconds = seconds * 10 + s[i] - '0';
    return month >= 1 && month <= 12 && day >= 1 && day <= 31 && seconds < 86400;
}

static void asset_name(const UpdateResult *r, WCHAR name[80])
{
    wsprintfW(name, r->portable ? L"snipz_%s_portable_x64.exe" : L"snipz_%s_win_setup_amd64.exe", r->tag + 1);
}

typedef struct {
    BYTE bytes[4096];
    DWORD size;
} Manifest;

static bool collect_manifest(const void *data, DWORD n, void *ctx)
{
    Manifest *m = ctx;
    if (n > sizeof m->bytes - m->size)
        return false;
    memcpy(m->bytes + m->size, data, n);
    m->size += n;
    return true;
}

/* Require exactly one checksum for the complete, case-sensitive file name. */
static bool lookup_digest(const Manifest *m, const WCHAR *name, BYTE digest[32])
{
    DWORD len = lstrlenW(name);
    bool found = false;
    for (DWORD i = 0; i < m->size;) {
        const BYTE *line = m->bytes + i;
        DWORD n = 0;
        while (i < m->size && m->bytes[i++] != '\n')
            n++;
        if (n && line[n - 1] == '\r')
            n--;
        if (n != 66 + len || line[64] != ' ' || line[65] != ' ')
            continue;
        DWORD j = 0;
        while (j < len && name[j] == line[66 + j])
            j++;
        if (j != len)
            continue;
        if (found)
            return false;
        found = true;
        for (j = 0; j < 64; ++j) {
            int c = line[j];
            if (c >= '0' && c <= '9')
                c -= '0';
            else if ((c | 32) >= 'a' && (c | 32) <= 'f')
                c = (c | 32) - 'a' + 10;
            else
                return false;
            if (j & 1)
                digest[j / 2] |= c;
            else
                digest[j / 2] = (BYTE)(c << 4);
        }
    }
    return found;
}

#define RELEASE_PATH UPDATE_REPO L"/releases/download/%s/%s"

static bool release_ready(UpdateResult *r)
{
    Manifest m = {0};
    WCHAR url[256], name[80];
    DWORD status;
    asset_name(r, name);
    wsprintfW(url, RELEASE_PATH, r->tag, L"SHA256SUMS.txt");
    if (!http_fetch(UPDATE_HOST, url, NULL, &status, collect_manifest, &m) || status != 200 ||
        !lookup_digest(&m, name, r->digest))
        return false;
    /* Avoid advertising a partially published release. Never download the full
     * installer on a timer. Close the probe immediately after the headers. */
    Http h;
    wsprintfW(url, RELEASE_PATH, r->tag, name);
    bool ok = http_get(&h, UPDATE_HOST, url, L"Range: bytes=0-1\r\n", true, &status) &&
              (status == 206 || status == 200);
    http_close(&h);
    return ok;
}

/* ---- check ------------------------------------------------------------------------- */

static bool latest_redirect(UpdateResult *r, const WCHAR *loc)
{
    const WCHAR *prefix = L"https://" UPDATE_HOST UPDATE_REPO L"/releases/tag/";
    if (wcsstr(loc, prefix) != loc || !release_tag(loc + lstrlenW(prefix)))
        return false;
    lstrcpyW(r->tag, loc + lstrlenW(prefix));
    r->state = version_cmp(r->tag, SNIPZ_VERSION) > 0 ? UPD_NEWER : UPD_LATEST;
    return true;
}

/* A cached 302 immediately after a release can point to yesterday's tag.
 * Request a fresh redirect, keeping the canonical endpoint for compatibility. */
static void latest_request(UpdateResult *r, const WCHAR *path)
{
    Http h;
    DWORD status;
    const WCHAR *headers = L"Cache-Control: no-cache, no-store\r\nPragma: no-cache\r\n";
    if (http_get(&h, UPDATE_HOST, path, headers, false, &status)) {
        if (status >= 300 && status < 400) {
            WCHAR loc[1024];
            DWORD size = sizeof loc;
            if (WH.headers(h.r, WINHTTP_QUERY_LOCATION, WINHTTP_HEADER_NAME_BY_INDEX, loc, &size, WINHTTP_NO_HEADER_INDEX) &&
                !latest_redirect(r, loc) && !lstrcmpW(loc, L"https://" UPDATE_HOST UPDATE_REPO L"/releases"))
                r->state = UPD_NONE;
        } else if (status == 404) {
            r->state = UPD_NONE;
        }
    }
    http_close(&h);
}

void update_check(UpdateResult *r)
{
    memset(r, 0, sizeof *r);
    if (!SNIPZ_UPSTREAM_UPDATES) {
        r->state = UPD_DISABLED;
        return;
    }
    r->state = UPD_ERROR;
    if (!wh_load())
        return;
    WCHAR path[256];
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    wsprintfW(path, UPDATE_REPO L"/releases/latest?check=%08lx%08lx", now.dwHighDateTime, now.dwLowDateTime);
    latest_request(r, path);
    if (r->state == UPD_ERROR || r->state == UPD_NONE)
        latest_request(r, UPDATE_REPO L"/releases/latest");
    r->portable = !update_installed_copy();
    if (r->state == UPD_NEWER && !release_ready(r))
        r->state = UPD_ERROR; /* retain tag so the UI can distinguish an unavailable asset */
}

/* ---- download ----------------------------------------------------------------------- */

static bool verified_setup(const BYTE *bytes, DWORD size, const BYTE expected[32])
{
    if (size < 32 * 1024 || bytes[0] != 'M' || bytes[1] != 'Z')
        return false;
    BYTE hash[32];
    sha256(bytes, size, hash);
    return !memcmp(hash, expected, sizeof hash);
}

HANDLE update_lock_setup(const WCHAR *path, const BYTE expected[32])
{
    HANDLE file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE)
        return NULL;
    LARGE_INTEGER size;
    if (GetFileSizeEx(file, &size) && size.QuadPart >= 32768 && size.QuadPart <= 64 * 1024 * 1024) {
        DWORD n = size.LowPart, read = 0;
        BYTE *bytes = mem_alloc(n);
        if (bytes) {
            bool ok = ReadFile(file, bytes, n, &read, NULL) && read == n && verified_setup(bytes, n, expected);
            mem_free(bytes);
            if (ok)
                return file;
        }
    }
    CloseHandle(file);
    return NULL;
}

bool update_download(const UpdateResult *r, WCHAR *path, int cap, void (*progress)(int, void *), void *ctx)
{
    if (!SNIPZ_UPSTREAM_UPDATES || r->state != UPD_NEWER || r->portable || !release_tag(r->tag) ||
        version_cmp(r->tag, SNIPZ_VERSION) <= 0 || !update_installed_copy() || !wh_load())
        return false;
    WCHAR tmp[MAX_PATH], url[256], name[80];
    DWORD n = GetTempPathW(MAX_PATH, tmp);
    if (!n || n + 48 >= MAX_PATH || cap < MAX_PATH)
        return false;
    wsprintfW(path, L"%ssnipz-%lu-%lu.exe", tmp, GetCurrentProcessId(), GetTickCount());
    asset_name(r, name);
    wsprintfW(url, RELEASE_PATH, r->tag, name);
    Http h;
    DWORD status;
    bool ok = false;
    if (http_get(&h, UPDATE_HOST, url, NULL, true, &status) && status == 200) {
        DWORD len = 0, sz = sizeof len;
        if (!WH.headers(h.r, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &len,
                        &sz, WINHTTP_NO_HEADER_INDEX))
            len = 0;
        enum { CHUNK = 64 * 1024, LIMIT = 64 * 1024 * 1024 };
        DWORD total = 0, capacity = 0, got;
        BYTE *buf = NULL;
        while (len <= LIMIT && total <= LIMIT) {
            if (capacity == total) {
                DWORD next = capacity ? MINI(capacity * 2, LIMIT + 1) : CHUNK;
                BYTE *grown = mem_grow(buf, next);
                if (!grown)
                    break;
                buf = grown;
                capacity = next;
            }
            if (!WH.read(h.r, buf + total, MINI(capacity - total, CHUNK), &got))
                break;
            if (!got) {
                if (progress) progress(-2, ctx); /* checking the downloaded file */
                ok = (!len || total == len) && verified_setup(buf, total, r->digest);
                break;
            }
            total += got;
            if (len && total > len)
                break;
            if (progress)
                progress(len ? (int)((unsigned long long)total * 100 / len) : -1, ctx);
        }
        if (ok) {
            HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
            ok = file != INVALID_HANDLE_VALUE;
            if (ok) {
                DWORD written;
                ok = WriteFile(file, buf, total, &written, NULL) && written == total;
                ok = CloseHandle(file) && ok;
                if (!ok)
                    DeleteFileW(path);
            }
        }
        mem_free(buf);
    }
    http_close(&h);
    return ok;
}

bool http_fetch(const WCHAR *host, const WCHAR *path, const WCHAR *headers, DWORD *status,
                bool (*sink)(const void *data, DWORD n, void *ctx), void *ctx)
{
    *status = 0;
    if (!wh_load())
        return false;
    enum { BUF = 64 * 1024 };
    BYTE *buf = mem_alloc(BUF);
    Http h;
    bool ok = buf && http_get(&h, host, path, headers, true, status) && (*status == 200 || *status == 206);
    for (DWORD got = 0; ok;) {
        ok = WH.read(h.r, buf, BUF, &got) != 0;
        if (!ok || !got)
            break; /* failed, or the end */
        if (!sink(buf, got, ctx)) {
            ok = false; /* the caller has enough, or gave up */
            break;
        }
    }
    if (buf)
        http_close(&h);
    mem_free(buf);
    return ok;
}

/* this program's folder, ending in a backslash; 0 when it cannot be told */
static int own_dir(WCHAR *dir)
{
    DWORD n = GetModuleFileNameW(NULL, dir, MAX_PATH);
    if (n >= MAX_PATH)
        n = 0;
    while (n > 0 && dir[n - 1] != L'\\')
        n--;
    dir[n] = 0;
    return (int)n;
}

bool update_installed_copy(void)
{
    WCHAR com[MAX_PATH + 16];
    if (!own_dir(com))
        return false;
    lstrcatW(com, L"snipz.com");
    return GetFileAttributesW(com) != INVALID_FILE_ATTRIBUTES;
}

void update_setup_cmd(Str *cmd, const WCHAR *setup)
{
    WCHAR arg[MAX_PATH + 8] = L"/D=";
    int n = own_dir(arg + 3);
    str_add_quoted(cmd, setup);
    str_add(cmd, L" /update");
    if (n > 1) {
        arg[3 + n - 1] = 0; /* without the last backslash */
        str_add(cmd, L" ");
        str_add_quoted(cmd, arg);
    }
}

int update_check_main(void)
{
    UpdateResult r;
    update_check(&r);
    if (r.state != UPD_NEWER)
        return EXIT_NOTHING;
    HWND d = ipc_find();
    if (d) {
        WCHAR *argv[2] = {L"_update", r.tag};
        Str reply = {0};
        ipc_call(d, 2, argv, &reply);
        str_free(&reply);
    }
    return EXIT_OK;
}
