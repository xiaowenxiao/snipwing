/* Update check and download (GitHub releases). Only ever runs in short-lived
 * helper processes, never in the background process. */
#pragma once
#include "common.h"

/* Set to zero for builds without release checks. */
#ifndef SNIPZ_UPSTREAM_UPDATES
#define SNIPZ_UPSTREAM_UPDATES 1
#endif

#ifndef UPDATE_REPO /* a test build may point elsewhere */
#define UPDATE_REPO L"/xiaowenxiao/snipz"
#endif
#define UPDATE_HOST L"github.com"
typedef enum {
    UPD_ERROR,  /* no network, GitHub unreachable, ... */
    UPD_NONE,   /* no release published yet */
    UPD_LATEST, /* this is the newest version */
    UPD_NEWER,  /* tag holds a newer release */
    UPD_DISABLED,
} UpdState;

typedef struct {
    UpdState state;
    WCHAR tag[32]; /* vYY.MMDD.SSSSS */
    BYTE digest[32]; /* SHA256SUMS.txt for this tag and asset */
    bool portable;
} UpdateResult;

int version_cmp(const WCHAR *a, const WCHAR *b); /* "1.0.0" vs "v1.0.1": <0, 0, >0 */

/* Blocking (a few seconds at most); call from a worker thread. */
void update_check(UpdateResult *r);

/* Download the verified installer for this release to %TEMP%. progress(percent, ctx) may be called
 * repeatedly with 0..100, or with -1 when the size is unknown, -2 while verifying. Blocking. */
bool update_download(const UpdateResult *release, WCHAR *path, int cap, void (*progress)(int, void *), void *ctx);

/* GET https://host/path, following redirects; the body goes to sink piece by piece
 * (false from it ends the transfer). headers: more request headers, each ending in
 * CR LF, or NULL. *status is set before the first piece: 200, or 206 for a range.
 * True when the whole body went through. Blocking. */
bool http_fetch(const WCHAR *host, const WCHAR *path, const WCHAR *headers, DWORD *status,
                bool (*sink)(const void *data, DWORD n, void *ctx), void *ctx);

/* An installed copy has snipz.com beside snipz.exe, in whatever folder was chosen:
 * the installer always writes both. The portable program is snipz.exe by itself. */
bool update_installed_copy(void);
/* Recheck the on-disk installer after the user confirmation. Hold until CreateProcess returns. */
HANDLE update_lock_setup(const WCHAR *path, const BYTE expected[32]);
/* The command that has the downloaded installer replace this copy, where it is:
 * "<setup>" /update "/D=<this program's folder>" */
void update_setup_cmd(Str *cmd, const WCHAR *setup);

/* `snipz.exe --update-check`: if a newer release exists, tell the background process. */
int update_check_main(void);
