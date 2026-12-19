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
    Check(OfficeJson() == L"{\"found\":false,\"sync\":false,\"skin\":\"none\"}", "office state without the file");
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
    Check(OfficeJson() == L"{\"found\":true,\"sync\":false,\"skin\":\"neon\"}", "office state, sync off");
    SyncBeforeAnswer();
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
    SyncBeforeAnswer();
    Check(StoredSkin() == Pick(L"", L"default"), "Office's none reaches Outlook as Default");
    WritePrivateProfileStringW(L"Choices", L"Skin", L"bogus", file.c_str());
    SyncBeforeAnswer();
    Check(StoredSkin() == Pick(L"ae", L"default"), "an unknown Office id falls back to ae");
    Check(StateJson(L"{}", OfficeJson()).find(L"\"office\":{\"found\":true,\"sync\":true,\"skin\":\"ae\"}") != std::wstring::npos,
          "the state answer carries the office object");

    // on-outlook: Outlook's skin for both.
    g_store[kSkinKey] = Pick(L"orc", L"default");
    SetOfficeSync(L"off");
    Check(IniString(file, L"Choices", L"SyncOutlook") == L"0", "off turns sync off");
    SetOfficeSync(L"on-outlook");
    Check(IniString(file, L"Choices", L"Skin") == L"orc", "on-outlook gives Outlook's skin to Office");
    Check(StoredSkin() == Pick(L"orc", L"default"), "on-outlook keeps Outlook's skin");

    // The newer of the two files wins.
    CreateDirectoryW(localDir.c_str(), nullptr);
    Sleep(20);
    WritePrivateProfileStringW(L"Choices", L"Skin", L"ink", g_officeFiles[1].c_str());
    Check(OfficeFile() == g_officeFiles[1], "the newer file is used");

    DeleteFileW(file.c_str());
    DeleteFileW(g_officeFiles[1].c_str());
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
