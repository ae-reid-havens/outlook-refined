// Checks the Sync with Office half of src/mod.cpp against a throwaway choices file in the
// temp folder. Built with the Windhawk API stubbed out (WH_EDITING) and OLKT_SYNC_TEST, which
// counts the messages meant for Office instead of posting them, so no running window is touched.
// Usage: node scripts/office-sync-test.mjs
#include "../src/mod.cpp"

#include <cstdlib>

int g_failures = 0;

void Check(bool ok, const char* what) {
    if (!ok) {
        ++g_failures;
        fprintf(stderr, "FAILED: %s\n", what);
    }
}

std::wstring Pick(const std::wstring& id, const std::wstring& setting) {
    return L"{\"id\":\"" + id + L"\",\"setting\":\"" + setting + L"\"}";
}

std::wstring StoredSkin() {
    auto it = g_store.find(kSkinKey);
    return it == g_store.end() ? std::wstring() : it->second;
}

bool Exists(const std::wstring& path) { return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES; }

// Sets a file's last write time to `seconds` after a fixed start, creating it when asked.
void Stamp(const std::wstring& path, int seconds, bool create) {
    if (create) WritePrivateProfileStringW(L"x", L"y", L"1", path.c_str());
    HANDLE h = CreateFileW(path.c_str(), FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
    ULARGE_INTEGER t;
    t.QuadPart = 132000000000000000ULL + (ULONGLONG)seconds * 10000000ULL;
    FILETIME ft = {t.LowPart, t.HighPart};
    SetFileTime(h, nullptr, nullptr, &ft);
    CloseHandle(h);
}

int main() {
    wchar_t temp[MAX_PATH];
    GetTempPathW(MAX_PATH, temp);
    std::wstring root = std::wstring(temp) + L"olkt-sync-test-" + std::to_wstring(GetCurrentProcessId());
    std::wstring storage = root + L"\\outlook-refined";
    CreateDirectoryW(root.c_str(), nullptr);
    CreateDirectoryW(storage.c_str(), nullptr);
    g_skinSetting = L"default";

    // The pick as the page reads it.
    Check(OutlookSkin(Pick(L"ae", L"default"), L"default") == L"ae", "a pick under the current setting");
    Check(OutlookSkin(Pick(L"", L"default"), L"default") == L"", "an empty pick is Outlook's own colors");
    Check(OutlookSkin(Pick(L"ae", L"default"), L"neon") == L"neon", "a changed setting replaces the pick");
    Check(OutlookSkin(Pick(L"bogus", L"default"), L"default") == L"", "an unknown id falls back to the setting");
    Check(OutlookSkin(L"", L"orc") == L"orc", "no pick: the setting");
    Check(OutlookSkin(L"{\"id\":\"a\\\"e\",\"setting\":\"default\"}", L"default") == L"", "an escaped id is refused");

    // No choices file: nothing is written, and nothing is created.
    FindOfficeFiles(storage + L"\\");
    std::wstring officeDir = root + L"\\office-skins", localDir = root + L"\\local@office-skins";
    std::wstring file = g_officeFiles[0];
    Check(!file.empty() && file.starts_with(officeDir + L"\\choices-S-") && file.ends_with(L".ini"), "the file path");
    Check(g_officeFiles[1].starts_with(localDir + L"\\choices-S-"), "the local@ file path");
    Check(OfficeFile().empty(), "no file found");
    Check(OfficeJson(OfficeFile()) == L"{\"found\":false,\"sync\":false,\"skin\":\"none\"}", "office state without the file");
    SetOfficeSync(L"on-outlook");
    StoreValue(L"olkt-skin", Pick(L"ae", L"default"));
    Check(!Exists(file) && !Exists(officeDir), "the file and its folder are never created");

    // The file exists, sync off: [Outlook] is written, Office's pick is not.
    CreateDirectoryW(officeDir.c_str(), nullptr);
    WritePrivateProfileStringW(L"Choices", L"Skin", L"neon", file.c_str());
    Check(OfficeFile() == file, "the file is found");
    StoreValue(L"olkt-skin", Pick(L"orchid", L"default"));
    Check(IniString(file, L"Outlook", L"Present") == L"1", "[Outlook] Present");
    Check(IniString(file, L"Outlook", L"Skin") == L"orchid", "[Outlook] Skin follows a pick");
    Check(IniString(file, L"Choices", L"Skin") == L"neon", "sync off leaves Office's pick alone");
    Check(OfficeJson(OfficeFile()) == L"{\"found\":true,\"sync\":false,\"skin\":\"neon\"}", "office state, sync off");
    SyncBeforeAnswer(OfficeFile());
    Check(StoredSkin() == Pick(L"orchid", L"default"), "sync off: Office's pick does not reach Outlook");

    // Only the three values turn the switch.
    SetOfficeSync(L"on");
    SetOfficeSync(L"on-outlook\n");
    Check(IniString(file, L"Choices", L"SyncOutlook").empty(), "other values are ignored");

    // Office's skin for both.
    int notified = g_officeNotified;
    SetOfficeSync(L"on-office");
    Check(IniString(file, L"Choices", L"SyncOutlook") == L"1", "on-office turns sync on");
    Check(StoredSkin() == Pick(L"neon", L"default"), "on-office takes Office's skin");
    Check(IniString(file, L"Outlook", L"Skin") == L"neon", "[Outlook] Skin follows Office's skin");
    Check(g_officeNotified == notified + 1, "Office is told about the switch");

    // A pick with sync on becomes Office's shared pick; Default writes none.
    notified = g_officeNotified;
    StoreValue(L"olkt-skin", Pick(L"phosphor", L"default"));
    Check(IniString(file, L"Choices", L"Skin") == L"phosphor", "a pick reaches Office");
    Check(g_officeNotified == notified + 1, "Office is told about a pick");
    StoreValue(L"olkt-skin", L"");
    Check(IniString(file, L"Choices", L"Skin") == L"none", "Default reaches Office as none");
    Check(IniString(file, L"Outlook", L"Skin").empty(), "[Outlook] Skin is empty for Default");

    // Auto light and dark: the pick also goes to the current mode's slot.
    WritePrivateProfileStringW(L"Choices", L"AutoLightDark", L"1", file.c_str());
    PCWSTR slot = WindowsLight() ? L"LightSkin" : L"DarkSkin";
    StoreValue(L"olkt-skin", Pick(L"terran", L"default"));
    Check(IniString(file, L"Choices", slot) == L"terran", "auto light and dark: the mode's slot");
    Check(OfficeSkin(file) == L"terran", "auto light and dark: Office's skin from the mode's slot");
    WritePrivateProfileStringW(L"Choices", slot, L"bogus", file.c_str());
    Check(OfficeSkin(file) == (WindowsLight() ? L"blue" : L"ae"), "an unknown id falls back to the mode's default");
    WritePrivateProfileStringW(L"Choices", L"AutoLightDark", nullptr, file.c_str());

    // Before an answer, with sync on, Office's pick reaches Outlook, under the current setting.
    WritePrivateProfileStringW(L"Choices", L"Skin", L"none", file.c_str());
    SyncBeforeAnswer(OfficeFile());
    Check(StoredSkin() == Pick(L"", L"default"), "Office's none reaches Outlook as Default");
    WritePrivateProfileStringW(L"Choices", L"Skin", L"bogus", file.c_str());
    SyncBeforeAnswer(OfficeFile());
    Check(StoredSkin() == Pick(L"ae", L"default"), "an unknown Office id falls back to ae");
    Check(StateJson(L"{}", OfficeJson(OfficeFile())).find(L"\"office\":{\"found\":true,\"sync\":true,\"skin\":\"ae\"}") != std::wstring::npos,
          "the state answer carries the office object");

    // on-outlook: Outlook's skin for both.
    g_store[kSkinKey] = Pick(L"orc", L"default");
    SetOfficeSync(L"off");
    Check(IniString(file, L"Choices", L"SyncOutlook") == L"0", "off turns sync off");
    SetOfficeSync(L"on-outlook");
    Check(IniString(file, L"Choices", L"Skin") == L"orc", "on-outlook gives Outlook's skin to Office");
    Check(StoredSkin() == Pick(L"orc", L"default"), "on-outlook keeps Outlook's skin");

    // Neither folder has targets.ini: the choices file written last wins.
    std::wstring local = g_officeFiles[1];
    CreateDirectoryW(localDir.c_str(), nullptr);
    WritePrivateProfileStringW(L"Choices", L"Skin", L"ink", local.c_str());
    Stamp(file, 100, false);
    Stamp(local, 200, false);
    Check(OfficeFile() == local, "no targets.ini: the newer choices file is used");

    // targets.ini decides when there is one: the stale folder's file can be newer.
    Stamp(officeDir + L"\\targets.ini", 300, true);
    Check(OfficeFile() == file, "the folder with targets.ini wins over a newer choices file");
    Stamp(localDir + L"\\targets.ini", 400, true);
    Check(OfficeFile() == local, "the newer targets.ini wins");
    Stamp(officeDir + L"\\targets.ini", 500, false);
    Check(OfficeFile() == file, "the newer targets.ini wins, the other way");
    DeleteFileW(file.c_str());
    Check(OfficeFile().empty(), "the winning folder has no choices file: none is used");
    WritePrivateProfileStringW(L"Choices", L"Skin", L"neon", file.c_str());
    Stamp(officeDir + L"\\targets.ini", 500, false);

    // [Office] Started beats targets.ini: the larger one is the running Office build.
    WritePrivateProfileStringW(L"Office", L"Started", L"1000", file.c_str());
    WritePrivateProfileStringW(L"Office", L"Started", L"2000", local.c_str());
    Check(OfficeFile() == local, "the larger Started wins over the newer targets.ini");
    WritePrivateProfileStringW(L"Office", L"Started", L"3000", file.c_str());
    Check(OfficeFile() == file, "the larger Started wins, the other way");
    WritePrivateProfileStringW(L"Office", L"Started", L"3000x", file.c_str());
    Check(OfficeFile() == local, "a Started that is not digits only counts as 0");
    WritePrivateProfileStringW(L"Office", L"Started", L"99999999999999999999", file.c_str());
    Check(OfficeFile() == local, "a Started too large for 64 bits counts as 0");
    WritePrivateProfileStringW(L"Office", L"Started", L"abc", local.c_str());
    Check(OfficeFile() == file, "no valid Started: the newer targets.ini decides");
    WritePrivateProfileStringW(L"Office", L"Started", nullptr, file.c_str());
    WritePrivateProfileStringW(L"Office", L"Started", nullptr, local.c_str());
    Check(OfficeFile() == file, "no Started at all: the newer targets.ini decides");
    DeleteFileW((officeDir + L"\\targets.ini").c_str());
    DeleteFileW((localDir + L"\\targets.ini").c_str());
    Stamp(file, 600, false);
    Stamp(local, 700, false);
    Check(OfficeFile() == local, "no Started and no targets.ini: the newer choices file");
    Stamp(officeDir + L"\\targets.ini", 500, true);
    Stamp(localDir + L"\\targets.ini", 400, true);

    // Flags are read whole, as Office does.
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"1", file.c_str());
    Check(IniFlag(file, L"Choices", L"SyncOutlook"), "flag 1");
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"1x", file.c_str());
    Check(!IniFlag(file, L"Choices", L"SyncOutlook"), "flag 1x is not a number: 0");
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"yes", file.c_str());
    Check(!IniFlag(file, L"Choices", L"SyncOutlook"), "flag yes: 0");
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"0", file.c_str());
    Check(!IniFlag(file, L"Choices", L"SyncOutlook"), "flag 0");
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"", file.c_str());
    Check(!IniFlag(file, L"Choices", L"SyncOutlook"), "empty flag: 0");

    // A file deleted under us is not recreated by any write batch.
    DeleteFileW(file.c_str());
    WriteOutlookSection(file);
    GiveSkinToOffice(file);
    Check(!Exists(file), "a deleted file is not recreated by the writes");
    g_skinSetting = L"default";
    SetOfficeSync(L"on-outlook");
    Check(!Exists(file), "SetOfficeSync does not recreate a deleted file");

    // At start: Office is told, and a setting changed while closed is a new pick.
    WritePrivateProfileStringW(L"Choices", L"Skin", L"ink", file.c_str());
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"1", file.c_str());
    g_skinSetting = L"neon";
    g_store[kSkinKey] = Pick(L"orc", L"default");
    notified = g_officeNotified;
    OfficeAtStart();
    Check(g_officeNotified > notified, "start tells Office");
    Check(IniString(file, L"Choices", L"Skin") == L"neon", "a setting changed while closed goes to Office");
    Check(StoredSkin() == Pick(L"neon", L"neon"), "the pick is stored under the new setting");
    g_store[kSkinKey] = Pick(L"orc", L"neon");
    WritePrivateProfileStringW(L"Choices", L"Skin", L"ink", file.c_str());
    OfficeAtStart();
    Check(IniString(file, L"Choices", L"Skin") == L"ink", "an unchanged setting leaves Office's pick");

    // Presence when the Office file appears after Outlook started: the first ask publishes
    // [Outlook] and tells Office, once.
    DeleteFileW(file.c_str());
    DeleteFileW(local.c_str());
    g_publishedFile.clear();
    g_skinSetting = L"neon";
    g_store[kSkinKey] = Pick(L"orc", L"neon");
    OfficeAtStart();
    Check(!Exists(file), "no file at start: nothing is created");
    WritePrivateProfileStringW(L"Choices", L"Skin", L"ink", file.c_str());
    notified = g_officeNotified;
    PublishToNewFile(OfficeFile());
    Check(IniString(file, L"Outlook", L"Present") == L"1", "a file that appears later gets [Outlook]");
    Check(IniString(file, L"Outlook", L"Skin") == L"orc", "and Outlook's skin");
    Check(g_officeNotified == notified + 1, "and Office is told");
    PublishToNewFile(OfficeFile());
    Check(g_officeNotified == notified + 1, "the same file is not announced twice");
    PublishToNewFile(L"");
    Check(g_officeNotified == notified + 1, "no file: nothing to announce");

    // A setting changed while Outlook was closed, with no saved pick: the last seen setting says so.
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"1", file.c_str());
    g_store.erase(kSkinKey);
    g_skinSetting = L"neon";
    g_testLastSetting.clear();
    OfficeAtStart();
    Check(g_testLastSetting == L"neon", "the first start records the baseline");
    Check(IniString(file, L"Choices", L"Skin") == L"ink", "no setting seen before: nothing goes to Office");
    OfficeAtStart();
    Check(IniString(file, L"Choices", L"Skin") == L"ink", "an unchanged setting leaves Office's pick");
    g_skinSetting = L"orc";
    OfficeAtStart();
    Check(IniString(file, L"Choices", L"Skin") == L"orc", "a setting changed while closed, no pick, goes to Office");
    Check(StoredSkin() == Pick(L"orc", L"orc"), "and is stored as the pick under the new setting");
    Check(g_testLastSetting == L"orc", "and becomes the last seen setting");
    // A pick saved under the current setting does not hide a changed one.
    g_store[kSkinKey] = Pick(L"ink", L"neon");
    g_skinSetting = L"neon";
    OfficeAtStart();
    Check(IniString(file, L"Choices", L"Skin") == L"neon", "a setting changed back is a pick too, past an older saved pick");

    // Turning the mod off removes [Outlook] from every choices file there is, tells Office, and
    // creates none.
    WritePrivateProfileStringW(L"Outlook", L"Present", L"1", file.c_str());
    WritePrivateProfileStringW(L"Outlook", L"Skin", L"ink", file.c_str());
    WritePrivateProfileStringW(L"Choices", L"SyncOutlook", L"1", file.c_str());
    DeleteFileW(g_officeFiles[1].c_str());
    notified = g_officeNotified;
    RemoveOutlookSections();
    Check(!IniFlag(file, L"Outlook", L"Present") && IniString(file, L"Outlook", L"Skin").empty(), "turn-off removes [Outlook]");
    Check(IniFlag(file, L"Choices", L"SyncOutlook"), "turn-off keeps the shared switch");
    Check(g_officeNotified == notified + 1, "turn-off tells Office");
    Check(!Exists(g_officeFiles[1]), "turn-off creates no file");

    DeleteFileW(file.c_str());
    DeleteFileW(g_officeFiles[1].c_str());
    DeleteFileW((officeDir + L"\\targets.ini").c_str());
    DeleteFileW((localDir + L"\\targets.ini").c_str());
    RemoveDirectoryW(officeDir.c_str());
    RemoveDirectoryW(localDir.c_str());
    RemoveDirectoryW(storage.c_str());
    RemoveDirectoryW(root.c_str());
    if (g_failures) {
        fprintf(stderr, "office sync test: %d failure(s)\n", g_failures);
        return 1;
    }
    printf("office sync test passed\n");
    return 0;
}
