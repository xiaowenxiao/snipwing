/* Offline by default. --live checks the published release from an older
 * test version and verifies its download without executing an installer. */
#define SNIPWING_VERSION L"25.0101.00001"
#include "../src/update.c"
#include <stdio.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "update test failed: line %d\n", __LINE__); return 1; } } while (0)

int main(int argc, char **argv)
{
    UpdateResult r = {.tag = L"v26.1214.65068"};
    WCHAR name[80], path[MAX_PATH];
    CHECK(release_tag(r.tag) && !release_tag(L"26.1214.65068") && !release_tag(L"v26.1214.65068-rc"));
    CHECK(!release_tag(L"v26.1/14.65068") && !release_tag(L"v26.1214.6506a"));
    CHECK(!release_tag(L"v26.1314.65068") && !release_tag(L"v26.1214.86400"));
    CHECK(version_cmp(L"v27.0101.00001", L"26.1231.86399") > 0);
    CHECK(version_cmp(r.tag, L"26.1214.65068") == 0 && version_cmp(r.tag, L"26.1214.65069") < 0);
    asset_name(&r, name);
    CHECK(!lstrcmpW(name, L"snipwing_26.1214.65068_win_setup_amd64.exe"));
    Manifest m = {0};
    const char line[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef  snipwing_26.1214.65068_win_setup_amd64.exe\r\n";
    CHECK(collect_manifest(line, sizeof line - 1, &m) && lookup_digest(&m, name, r.digest));
    CHECK(r.digest[0] == 1 && r.digest[31] == 239);
    m.bytes[0] = 'z';
    CHECK(!lookup_digest(&m, name, r.digest));
    m.bytes[0] = '0';
    CHECK(collect_manifest(line, sizeof line - 1, &m) && !lookup_digest(&m, name, r.digest));
    CHECK(!collect_manifest(line, 4097, &m));
    r.portable = true;
    asset_name(&r, name);
    CHECK(!lstrcmpW(name, L"snipwing_26.1214.65068_portable_x64.exe") && !lookup_digest(&m, name, r.digest));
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
            CHECK(DeleteFileW(path));
        }
    }
    return 0;
}
