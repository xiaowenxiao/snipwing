/* Offline by default. --live checks the published release from an older
 * test version and verifies its download without executing an installer. */
#define SNIPZ_VERSION L"25.0101.00001"
#include "../src/update.c"
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "update test failed: line %d\n", __LINE__); return 1; } } while (0)

int main(int argc, char **argv)
{
    UpdateResult r = {.tag = L"v26.1214.65068"};
    WCHAR name[80], path[MAX_PATH];
    UpdateResult probe = {0};
    CHECK(latest_redirect(&probe, L"https://github.com/xiaowenxiao/snipz/releases/tag/v26.1216.64759"));
    CHECK(probe.state == UPD_NEWER && !lstrcmpW(probe.tag, L"v26.1216.64759"));
    CHECK(latest_redirect(&probe, L"https://github.com/xiaowenxiao/snipz/releases/tag/v25.0101.00001"));
    CHECK(probe.state == UPD_LATEST);
    CHECK(!latest_redirect(&probe, L"https://github.com/other/snipz/releases/tag/v26.1216.64759"));
    CHECK(!latest_redirect(&probe, L"https://github.com/xiaowenxiao/snipz/releases/tag/v26.1216.64759?test"));
    CHECK(!latest_redirect(&probe, L"http://github.com/xiaowenxiao/snipz/releases/tag/v26.1216.64759"));
    CHECK(release_tag(r.tag) && !release_tag(L"26.1214.65068") && !release_tag(L"v26.1214.65068-rc"));
    CHECK(!release_tag(L"v26.1/14.65068") && !release_tag(L"v26.1214.6506a"));
    CHECK(!release_tag(L"v26.1314.65068") && !release_tag(L"v26.1214.86400"));
    CHECK(version_cmp(L"v27.0101.00001", L"26.1231.86399") > 0);
    CHECK(version_cmp(r.tag, L"26.1214.65068") == 0 && version_cmp(r.tag, L"26.1214.65069") < 0);
    asset_name(&r, name);
    CHECK(!lstrcmpW(name, L"snipz_26.1214.65068_win_setup_amd64.exe"));
    Manifest m = {0};
    const char line[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef  snipz_26.1214.65068_win_setup_amd64.exe\r\n";
    CHECK(collect_manifest(line, sizeof line - 1, &m) && lookup_digest(&m, name, r.digest));
    CHECK(r.digest[0] == 1 && r.digest[31] == 239);
    m.bytes[0] = 'z';
    CHECK(!lookup_digest(&m, name, r.digest));
    m.bytes[0] = '0';
    CHECK(collect_manifest(line, sizeof line - 1, &m) && !lookup_digest(&m, name, r.digest));
    CHECK(!collect_manifest(line, 4097, &m));
    r.portable = true;
    asset_name(&r, name);
    CHECK(!lstrcmpW(name, L"snipz_26.1214.65068_portable_x64.exe") && !lookup_digest(&m, name, r.digest));
    static BYTE fake[32768] = {'M','Z'};
    sha256(fake, sizeof fake, r.digest);
    CHECK(verified_setup(fake, sizeof fake, r.digest));
    fake[10] ^= 1;
    CHECK(!verified_setup(fake, sizeof fake, r.digest));
    CHECK(!verified_setup(fake, 1, r.digest));
    puts("PASS: release tags, ordering, asset names, checksum parsing and tamper rejection");
    if (argc > 1 && !strcmp(argv[1], "--live")) {
        update_check(&r);
        printf("state=%d portable=%d tag=%ls\n", r.state, r.portable, r.tag);
        CHECK(r.state == UPD_NEWER);
        if (r.portable)
            CHECK(!update_download(&r, path, MAX_PATH, NULL, NULL));
        else {
            CHECK(update_download(&r, path, MAX_PATH, NULL, NULL));
            HANDLE verified = update_lock_setup(path, r.digest);
            CHECK(verified != NULL);
            CHECK(CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL) == INVALID_HANDLE_VALUE);
            CloseHandle(verified);
            r.digest[0] ^= 1;
            CHECK(!update_lock_setup(path, r.digest));
            CHECK(DeleteFileW(path));
        }
    }
    return 0;
}
