// ==WindhawkMod==
// @id              outlook-refined
// @name            Outlook Refined
// @description     Restyles new Outlook: 18 skins, favorites groups, per-account compose buttons, folder colors, a resizable pane, a month-grid agenda, Other under Focused, a tidier calendar and reading pane, snooze choices, in-place From switching, print layout
// @version         0.13.1
// @author          Analytic Endeavors
// @homepage        https://analyticendeavors.com/
// @github          https://github.com/ae-reid-havens
// @include         olk.exe
// @architecture    x86-64
// @license         MIT
// @compilerOptions -lole32 -loleaut32 -lurlmon -lbcrypt
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Outlook Refined

Restyles the new Outlook for Windows (olk.exe) from inside its own page. The mod
adds one script to each Outlook window when the window is created, and the
script stops at once unless the page is one of Outlook's own. It opens no ports
and brings nothing of its own down from the network: every asset it draws with
is in this file. It reads your account addresses from Outlook's own storage, to
label the folder tree. It calls Outlook's mail service when the agenda, month
grid or Other card is on, and after each From switch, as described below.

[![Visit analyticendeavors.com](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/visit-analyticendeavors-v1.png)](https://analyticendeavors.com/?utm_source=outlook-refined&utm_medium=windhawk-readme&utm_campaign=readme-cta)

**Made by Analytic Endeavors.** We're Microsoft MVPs who help teams get more from Power BI and
Microsoft Fabric: report design, semantic models, training and custom apps. This mod is one of
our free community tools. If your team needs a hand with its data and reporting work, we'd like
to hear from you.

![Outlook cycling through its skins](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/skins-hero-v1.webp)

![Folder pane](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/folder-pane.png)

Restart Outlook after enabling the mod. A changed setting reaches each open
Outlook window the next time you switch to it.

**What it asks Outlook for.** The agenda, month grid and Other inbox card read
your calendar and inbox through Outlook's own mail service, from inside its
page, signed with the session Outlook already holds: the mod keeps the request
headers Outlook sets, in memory, and reuses them. Those features refresh every
few minutes while they are on, and each is off until you turn it on. Switch
From in place is on by default and uses the same service after a From switch:
it looks up the new draft, checks that the old draft (and, for a reply,
Outlook's copy of the original in the new account) sits in that account's
Drafts folder, and moves those up to two items to Deleted Items, where they can
be recovered. Turn off Switch From in place to stop it. Nothing is stored,
logged or sent anywhere else, and no credential is written down.

**Where your edits are kept.** Groups, renames, folds, account order, folder
colors and the pane and card sizes are saved in Windhawk's own storage for this mod, so they
leave when the mod does. State an earlier version wrote into Outlook's own local
storage is moved across the first time this one runs. Other Outlook windows
that are already open pick up a change as soon as you move into them.

**Folder pane:** Favorites in groups that fold (right-click a group header for
its menu, drag a favorite to move it, Shift+right-click it to rename or move
it), per-account compose buttons, short account labels (shared mailboxes
included), a color for any folder (Shift+right-click it, then Color..., with
Outlook's own palette in light and dark), a resizable pane, account trees under
one foldable heading, accounts reordered by dragging.

**Agenda:** today and the next days from every account's calendar at the bottom
of the folder pane, with a join button for online meetings, under a month grid
shaded by booked hours. **Other inbox:** the newest Other conversations below
the Focused list. All three start off: turn them on in this mod's Settings tab.

![Agenda and the Other inbox card](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/other-inbox.png)

**Calendar:** one row per account, compact time zones, start and end times on
event tiles, overlapping events cascaded or merged.

**Reading pane:** To and Cc on one line, a compact blocked-content bar, a
readable body width. **Ribbon:** the group-name row under the buttons goes.

**Snooze:** Outlook's snooze menus (Snooze in a message's right-click menu, and
the ribbon's Snooze button) offer Later today, Tomorrow AM (9 AM), Tomorrow PM
(1 PM), This weekend (Saturday 9 AM), Next Monday and Next Tuesday (9 AM), and
Choose a date. Later today shows while Outlook offers it, times follow Outlook's
12 or 24-hour clock, and a choice a week out shows its date. Each choice is
handed to Outlook's own snooze code inside the page,
so the message is snoozed exactly as Outlook's own presets do it; the mod sends
nothing itself. A message open in a window of its own may keep Outlook's presets.

**Skins:** a Skins tab on the ribbon, beside Home, View and Help, recolors
the whole window in one of 18 skins, the same ones as the Skins for Office mod:
Everyday (Analytic Endeavors, Blue Hills, Classic Gray and more), Vintage (Blue,
Silver and Black, after Office 2007) and Fun (Phosphor Terminal, Neon Grid and
more). Grays take the skin's colors and Outlook's blues its accent. Every skin
comes in a light and a dark version, and Outlook's own Light or Dark setting
picks which one shows. Default goes back to Outlook's own. The Skin setting picks one
too, for when an Outlook update moves the ribbon; a pick on the tab is kept until
that setting changes.

![The Skins tab](https://raw.githubusercontent.com/ae-reid-havens/outlook-refined/main/docs/skins-tab-v1.webp)

**Sync with Office.** With the [Skins for Office](https://windhawk.net/mods/office-skins) mod
1.2.0 or later installed, the Skins tab has a Sync with Office button. It is one switch shared by both mods (in
Word, Excel and PowerPoint it is Office and Outlook): while it is on, a skin picked in Outlook goes
to Word, Excel and PowerPoint, and one picked there reaches Outlook the next time you switch to
its window. Turning it on while the two show different skins asks which one both should use. An
Office app set to Just this app keeps its own skin. The switch and the shared skin live in Skins
for Office's choices file, which Outlook reads and writes but never creates; Outlook also notes
there which skin it shows, and tells open Office windows to read the file again after a change.
Turning this mod off while Outlook is open takes that note out again, so Office stops offering
Office and Outlook. Turned off while Outlook is closed, the note stays until this mod runs again;
removed while Outlook is closed, it stays for good. Meanwhile Office keeps offering Office and
Outlook, and a pick in Office still changes Word, Excel and PowerPoint as usual. The file is
found next to this mod's own storage folder, where Windhawk keeps Skins for Office's. While Skins
for Office is paused, a pick in Outlook becomes the shared skin but Office keeps its own colors
until the pause ends.

**From, another account:** picking an address from another account in a
draft's From menu moves the draft to that account in the same window instead
of opening a blank message: recipients, subject and text stay, the new
account's signature goes in, and a reply keeps its thread. It is Outlook's own
built-in switch, which ships turned off; the mod turns it on for that one
choice. The old draft goes to Deleted Items once the new one is saved, and so
does the copy of the original that Outlook puts in the new account's Drafts
for a reply; each is moved only after checking it sits in Drafts. Where an
organization does not allow items to move between accounts, Outlook opens a
new message as before, with the recipients, subject and written text carried
in.

**Print:** printing a message prints the message, not the whole window: the
panes, ribbon and buttons go, panes that scroll are released so nothing is cut
off, quoted replies can be lightened or dropped, pictures and tables are kept
whole, and anything too wide for the page is scaled down to fit.

**Display languages.** Outlook's parts, folders, messages and events are read
from Outlook's own data, so the mod works in any display language and with a
24-hour clock. A few things still read English words: the compact
blocked-content bar knows only Outlook's English notice; print knows only reply
headers written in English ("From:", "Sent:"), which follow the sender's
language, and only the English "+2 others" recipient chip; "Hide 'Add account'"
on its own finds that row by its English name; and the agenda hides only the
English "Microsoft Teams meeting" location. The mod's own menus and labels are
in English.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- favoritesGroups: true
  $name: Favorites groups
  $description: Show favorites in groups that fold. Starts with an Outgoing group (Drafts, Sent, Outbox) and a Junk group
- hiddenFolders: [""]
  $name: Hidden favorites
  $description: Favorite folder names to hide, as Outlook shows them (for example "Archive")
- composeButtons:
  - - account: ""
      $name: Account address
    - label: ""
      $name: Button label
    - color: "#0f6cbd"
      $name: Button color
  $name: Compose buttons
  $description: One button per account at the top of Favorites; a new email starts from that account
- accountLabels:
  - - account: ""
      $name: Account address
    - label: ""
      $name: Short label
  $name: Account labels
  $description: Short names for accounts and shared mailboxes in the folder pane, pattern groups and the calendar list
- primaryAccount: ""
  $name: Primary account address
  $description: Leave empty to detect it. Outlook names the primary account's folders without an address suffix
- accountsHeading: Accounts
  $name: Accounts heading
  $description: Heading that folds every account tree. Empty for none
- hideAccountTrees: false
  $name: Hide account trees
- hideAddAccount: false
  $name: Hide "Add account"
- resizablePane: true
  $name: Resizable folder pane
  $description: Drag the pane's right edge; double-click it to reset
- paneWidth: 0
  $name: Folder pane width (px)
  $description: 0 keeps Outlook's own width. A width set by dragging the pane's edge wins; double-click the edge to return to this one
- agenda: false
  $name: Agenda under the folder pane
  $description: Today and the next days from every account's calendar, with a join button for online meetings. Reads your calendar through Outlook's own mail service, signed with the session Outlook already holds, and refreshes every five minutes while it is on. Nothing is stored or sent anywhere else
- agendaDays: 3
  $name: Agenda days
  $description: Days the agenda lists, today included (1 to 14)
- monthHeatMap: false
  $name: Month grid above the agenda
  $description: Each day shaded by its booked hours; the arrows browse other months. Needs the agenda above to be on, and reads the same calendar data through Outlook's session
- otherCard: false
  $name: Other inbox under Focused
  $description: While an inbox shows its Focused tab, its newest Other conversations sit below the list. A button by the tabs switches back to Outlook's own tabs. Reads the Other list through Outlook's session and refreshes every two minutes while it is on
- calendarRowPerAccount: true
  $name: Calendar, one row per account
- calendarPaneWidth: 180
  $name: Calendar pane width (px)
  $description: 0 keeps Outlook's own width
- compactTimeZones: true
  $name: Calendar, compact time zones
- tileTimes: true
  $name: Calendar, times on event tiles
- overlapLayout: merge
  $name: Calendar, overlapping events
  $options:
  - none: Outlook's layout
  - cascade: Cascade
  - merge: Cascade, and merge larger overlaps into one tile
- mergeAt: 3
  $name: Merge at this many overlapping events
- oneLineRecipients: true
  $name: Reading pane, To and Cc on one line
- blockedContentChip: true
  $name: Reading pane, compact blocked-content bar
- readingWidth: 90ch
  $name: Reading pane, body width
  $description: A CSS width such as 90ch or 800px. Empty for Outlook's own
- hideRibbonGroupLabels: true
  $name: Ribbon, hide group names
- snoozeChoices: true
  $name: Snooze choices
  $description: Outlook's snooze menus offer Later today, Tomorrow AM (9 AM), Tomorrow PM (1 PM), This weekend (Saturday 9 AM), Next Monday and Next Tuesday (9 AM), and Choose a date
- fromSwitch: true
  $name: Switch From in place
  $description: Picking another account in a draft's From menu moves the draft to that account in the same window instead of opening a blank message. Where an organization does not allow items to move between accounts, the new message Outlook opens gets the recipients, subject and text written so far. On by default; after a switch it moves the old draft, and a reply's copy of the original in the new account's Drafts, to Deleted Items through Outlook's mail service. Turn it off to stop those calls
- skin: default
  $name: Skin
  $description: Recolors the whole window. The Skins tab on the ribbon picks one too; a pick there is kept until this setting changes
  $options:
  - default: Default (Outlook's own colors)
  - ae: Analytic Endeavors
  - blue: Blue Hills
  - classic: Classic Gray
  - orchid: Midnight Orchid
  - frost: Arctic Frost
  - paper: Graph Paper
  - ink: High Contrast Ink
  - vintageblue: Vintage Blue
  - vintagesilver: Vintage Silver
  - vintageblack: Vintage Black
  - phosphor: Phosphor Terminal
  - neon: Neon Grid
  - starship: Starship Console
  - hazard: Hazard Suit
  - orc: Orc Hall
  - terran: Terran Console
  - eggplant: Eggplant
  - noir: Noir
- printCompactHeader: true
  $name: Print, compact header
  $description: Drops the avatar and action buttons and tightens the sender block, so more of the message fits the first page
- printFit: overflow
  $name: Print, fit to the page width
  $options:
  - none: Never
  - overflow: Only when the message is too wide
  - always: Always
- printKeepChartsWhole: true
  $name: Print, keep pictures and tables whole
  $description: Never split a picture, table or code block across two pages
- printQuotedReplies: lighten
  $name: Print, quoted replies
  $options:
  - show: Print them as they are
  - lighten: Print them smaller and gray
  - hide: Leave them out
*/
// ==/WindhawkModSettings==

#include <unknwn.h>
#include <bcrypt.h>
#include <sddl.h>
#include <urlmon.h>

#include <atomic>
#include <cstdarg>
#include <cstdio>
#include <map>
#include <string>
#include <string_view>
#include <vector>

// Interface ids and vtable slots from WebView2.h (Microsoft.Web.WebView2 SDK
// 1.0.3179.45, BSD licence). COM vtables are a stable ABI, so slots never move.
constexpr GUID kIID_IUnknown = {0x00000000, 0x0000, 0x0000, {0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
constexpr GUID kIID_EnvCompleted = {0x4e8a3389, 0xc9d8, 0x4bd2, {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}};
constexpr GUID kIID_ControllerCompleted = {0x6c4819f3, 0xc9b7, 0x4260, {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}};
constexpr GUID kIID_CompositionCompleted = {0x02fab84b, 0x1428, 0x4fb7, {0xad, 0x45, 0x1b, 0x2e, 0x64, 0x73, 0x61, 0x84}};
constexpr GUID kIID_ScriptAdded = {0xb99369f3, 0x9b11, 0x47b5, {0xbc, 0x6f, 0x8e, 0x78, 0x95, 0xfc, 0xea, 0x17}};
constexpr GUID kIID_Env3 = {0x80a22ae3, 0xbe7c, 0x4ce2, {0xaf, 0xe1, 0x5a, 0x50, 0x05, 0x6c, 0xde, 0xeb}};
constexpr GUID kIID_Env10 = {0xee0eb9df, 0x6f12, 0x46ce, {0xb5, 0x3f, 0x3f, 0x47, 0xb9, 0xc9, 0x28, 0xe0}};
constexpr GUID kIID_Controller = {0x4d00c0d1, 0x9434, 0x4eb6, {0x80, 0x78, 0x86, 0x97, 0xa5, 0x60, 0x33, 0x4f}};
constexpr GUID kIID_WebMessageReceived = {0x57213f19, 0x00e6, 0x49fa, {0x8e, 0x07, 0x89, 0x8e, 0xa0, 0x1e, 0xcb, 0xd2}};

enum {
    kEnv_CreateController = 3,
    kEnv3_CreateCompositionController = 9,
    kEnv10_CreateControllerWithOptions = 21,
    kEnv10_CreateCompositionControllerWithOptions = 22,
    kController_GetParentWindow = 21,
    kController_Close = 24,
    kController_GetCoreWebView2 = 25,
    kWebView_AddScriptOnDocumentCreated = 27,
    kWebView_RemoveScriptOnDocumentCreated = 28,
    kWebView_ExecuteScript = 29,
    kWebView_PostWebMessageAsString = 33,
    kWebView_AddWebMessageReceived = 34,
    kWebView_RemoveWebMessageReceived = 35,
    kArgs_GetSource = 3,
    kArgs_TryGetWebMessageAsString = 5,
    kHandler_Invoke = 3,
};

// The page script (src/page.js), stitched in by build.mjs.
const wchar_t kPageScript[] = LR"olkt(/*@@PAGE@@*/)olkt";

// ==== settings to OLKT_CONFIG ====

// A JSON string literal. U+2028 and U+2029 are escaped too: JSON allows them raw,
// older JavaScript string literals do not.
std::wstring JsonString(PCWSTR text) {
    std::wstring out = L"\"";
    for (const wchar_t* p = text; *p; ++p) {
        wchar_t c = *p;
        if (c == L'"' || c == L'\\') {
            out += L'\\';
            out += c;
        } else if (c < 0x20 || c == 0x2028 || c == 0x2029) {
            wchar_t buf[8];
            swprintf(buf, 8, L"\\u%04x", (unsigned)c);
            out += buf;
        } else {
            out += c;
        }
    }
    return out + L"\"";
}

std::wstring StringSetting(PCWSTR name, ...) {
    va_list args;
    va_start(args, name);
    wchar_t key[128];
    vswprintf(key, 128, name, args);
    va_end(args);
    PCWSTR value = Wh_GetStringSetting(key);
    std::wstring out = value;
    Wh_FreeStringSetting(value);
    return out;
}

void AddField(std::wstring& json, PCWSTR name, const std::wstring& value) {
    if (json.size() > 1) json += L",";
    json += JsonString(name) + L":" + value;
}

void AddBool(std::wstring& json, PCWSTR name) { AddField(json, name, Wh_GetIntSetting(name) ? L"true" : L"false"); }
void AddInt(std::wstring& json, PCWSTR name) { AddField(json, name, std::to_wstring(Wh_GetIntSetting(name))); }
void AddString(std::wstring& json, PCWSTR name) { AddField(json, name, JsonString(StringSetting(name).c_str())); }

// A list setting as a JSON array. `fields` empty: a list of strings; otherwise a
// list of objects with those fields. Entries whose first field is empty are skipped.
void AddList(std::wstring& json, PCWSTR name, std::initializer_list<PCWSTR> fields) {
    std::wstring arr = L"[";
    for (int i = 0; i < 100; ++i) {
        std::wstring item;
        if (fields.size() == 0) {
            std::wstring value = StringSetting(L"%s[%d]", name, i);
            if (value.empty()) continue;
            item = JsonString(value.c_str());
        } else {
            item = L"{";
            bool first = true;
            for (PCWSTR field : fields) {
                std::wstring value = StringSetting(L"%s[%d].%s", name, i, field);
                if (first && value.empty()) break;
                if (!first) item += L",";
                item += JsonString(field) + L":" + JsonString(value.c_str());
                first = false;
            }
            if (first) continue;
            item += L"}";
        }
        if (arr.size() > 1) arr += L",";
        arr += item;
    }
    AddField(json, name, arr + L"]");
}

// ==== the mod's own saved state ====

// Edits made inside Outlook (groups, renames, folds, account order, folder colors, pane and card
// sizes) are the mod's state, not Outlook's, so they live in Windhawk's storage and
// leave with the mod. The page asks for them over the WebView's message channel, again
// whenever its window is shown or focused or the pointer or a drag comes into it, and
// sends each change back the same way (see MessageReceived). Only the asking window is
// ever answered, on its own thread: nothing is pushed to other WebViews, which may be
// showing third-party pages.
constexpr PCWSTR kStoreKeys[] = {
    L"olkt-favorites", L"olkt-account-order", L"olkt-folds",        L"olkt-pane-width",
    L"olkt-agenda-height", L"olkt-other-height", L"olkt-other-split", L"olkt-other-folds",
    L"olkt-folder-colors", L"olkt-skin",
};
constexpr size_t kStoreMaxChars = 65536;  // read buffer, so a larger value an older version saved still loads
// The longest value written: Windhawk's portable storage (an INI file) accepts more but reads
// back only the length modulo 32,768.
constexpr size_t kStoreMaxWriteChars = 32767;

SRWLOCK g_storeLock = SRWLOCK_INIT;
std::map<std::wstring, std::wstring> g_store;

void LoadStore() {
    std::vector<wchar_t> buffer(kStoreMaxChars);
    AcquireSRWLockExclusive(&g_storeLock);
    g_store.clear();
    for (PCWSTR key : kStoreKeys) {
        buffer[0] = L'\0';
        if (Wh_GetStringValue(key, buffer.data(), buffer.size()) && buffer[0]) g_store[key] = buffer.data();
    }
    ReleaseSRWLockExclusive(&g_storeLock);
}

// The saved state as a JSON object, for the answer to a page that asks for it. The
// current settings ride along under "config", so an open window that started on older
// ones can start again on these, and Skins for Office's state under "office".
std::wstring StateJson(const std::wstring& config, const std::wstring& office) {
    std::wstring object = L"{\"config\":" + (config.empty() ? std::wstring(L"null") : config) + L",\"office\":" + office;
    AcquireSRWLockShared(&g_storeLock);
    for (const auto& [key, value] : g_store) {
        object += L"," + JsonString(key.c_str()) + L":" + JsonString(value.c_str());
    }
    ReleaseSRWLockShared(&g_storeLock);
    return object + L"}";
}

// A key made at load time and put in the page script, which no other page can read.
// Every message must carry it, so a page in another WebView, an add-in dialog for
// instance, cannot ask for the state or change it even though it shares the channel.
std::wstring g_key;

void MakeKey() {
    unsigned char bytes[16] = {};
    if (!BCRYPT_SUCCESS(BCryptGenRandom(nullptr, bytes, sizeof(bytes), BCRYPT_USE_SYSTEM_PREFERRED_RNG))) {
        // No randomness is a reason to carry no state, not a reason to accept anyone's.
        g_key.clear();
        return;
    }
    static constexpr wchar_t kHex[] = L"0123456789abcdef";
    g_key.clear();
    for (unsigned char b : bytes) {
        g_key += kHex[b >> 4];
        g_key += kHex[b & 0xF];
    }
}

SRWLOCK g_scriptLock = SRWLOCK_INIT;
std::wstring g_script;
std::wstring g_config; // the settings without the key, for state answers
std::wstring g_skinSetting; // the "skin" setting, for Sync with Office

// Wraps the page as `{ const OLKT_CONFIG = {...}; <page> }`. Windows created after a
// settings change get the new settings; open windows get them in their next state
// answer and start the page again on them.
void BuildScript() {
    std::wstring json = L"{";
    AddBool(json, L"favoritesGroups");
    AddList(json, L"hiddenFolders", {});
    AddList(json, L"composeButtons", {L"account", L"label", L"color"});
    AddList(json, L"accountLabels", {L"account", L"label"});
    AddString(json, L"primaryAccount");
    AddString(json, L"accountsHeading");
    AddBool(json, L"hideAccountTrees");
    AddBool(json, L"hideAddAccount");
    AddBool(json, L"resizablePane");
    AddInt(json, L"paneWidth");
    AddBool(json, L"agenda");
    AddInt(json, L"agendaDays");
    AddBool(json, L"monthHeatMap");
    AddBool(json, L"otherCard");
    AddBool(json, L"calendarRowPerAccount");
    AddInt(json, L"calendarPaneWidth");
    AddBool(json, L"compactTimeZones");
    AddBool(json, L"tileTimes");
    AddString(json, L"overlapLayout");
    AddInt(json, L"mergeAt");
    AddBool(json, L"oneLineRecipients");
    AddBool(json, L"blockedContentChip");
    AddString(json, L"readingWidth");
    AddBool(json, L"hideRibbonGroupLabels");
    AddBool(json, L"snoozeChoices");
    AddBool(json, L"fromSwitch");
    AddString(json, L"skin");
    AddBool(json, L"printCompactHeader");
    AddString(json, L"printFit");
    AddBool(json, L"printKeepChartsWhole");
    AddString(json, L"printQuotedReplies");
    // The key stays out of what is answered: an answer can land on a page that has just
    // navigated away from Outlook.
    std::wstring config = json + L"}";
    AddField(json, L"key", JsonString(g_key.c_str()));
    json += L"}";
    std::wstring script = L"{\nconst OLKT_CONFIG = " + json + L";\n" + kPageScript + L"\n}";
    std::wstring skin = StringSetting(L"skin");
    AcquireSRWLockExclusive(&g_scriptLock);
    g_script.swap(script);
    g_config.swap(config);
    g_skinSetting.swap(skin);
    ReleaseSRWLockExclusive(&g_scriptLock);
}

std::wstring CurrentConfig() {
    AcquireSRWLockShared(&g_scriptLock);
    std::wstring config = g_config;
    ReleaseSRWLockShared(&g_scriptLock);
    return config;
}

// ==== WebView2 hooks ====

void* Slot(IUnknown* obj, int index) {
    return (*reinterpret_cast<void***>(obj))[index];
}

// COM objects of ours that WebView2 still holds. Their code lives in this DLL, so
// Wh_ModUninit waits for them: a call into an unloaded mod would crash Outlook.
std::atomic<int> g_liveObjects{0};

using Invoke_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HRESULT, IUnknown*);
HRESULT Forward(IUnknown* handler, HRESULT hr, IUnknown* result) {
    return reinterpret_cast<Invoke_t>(Slot(handler, kHandler_Invoke))(handler, hr, result);
}

// Set while the mod is being taken out: no new window is touched from here on.
std::atomic<bool> g_unloading{false};

// EventRegistrationToken from eventtoken.h: one INT64, so an add/remove pair can be
// called through the vtable without pulling in the WinRT headers.
struct EventToken {
    INT64 value;
};

// ==== state the page sends back ====

// The hosts Outlook itself serves, the same list the page script checks. The host comes
// from the URL parser, so it carries no user name, port or brackets, and an IDN host is
// already punycode; only a trailing dot and case are left to deal with.
bool OutlookHost(std::wstring_view host) {
    // The same eight the page script's own regex accepts; the two lists have to agree,
    // or the script runs on a host whose writes are then thrown away here.
    static constexpr std::wstring_view kHosts[] = {
        L"outlook.office.com",        L"outlook.office365.com",     L"outlook.live.com",
        L"outlook-sdf.office.com",    L"outlook-sdf.office365.com", L"outlook-sdf.live.com",
        L"outlook.cloud.microsoft",   L"outlook-sdf.cloud.microsoft",
    };
    if (!host.empty() && host.back() == L'.') host.remove_suffix(1);
    std::wstring lowered(host);
    for (wchar_t& c : lowered) c = (c >= L'A' && c <= L'Z') ? (wchar_t)(c - L'A' + L'a') : c;
    for (std::wstring_view known : kHosts) {
        if (lowered == known) return true;
        // A label boundary, so outlook.office.com.example.net is not a match.
        if (lowered.size() > known.size() + 1 && lowered.ends_with(known) &&
            lowered[lowered.size() - known.size() - 1] == L'.') {
            return true;
        }
    }
    return false;
}

// The document that sent the message, as the browser recorded it, not as the page says.
// Anything that is not https on one of Outlook's own hosts is refused, about:blank,
// data: and srcdoc documents included.
bool FromOutlook(PCWSTR url) {
    if (!url || !*url) return false;
    IUri* uri = nullptr;
    if (FAILED(CreateUri(url, Uri_CREATE_CANONICALIZE, 0, &uri)) || !uri) return false;
    BSTR scheme = nullptr;
    BSTR host = nullptr;
    // The scheme by name rather than by enum value: one less number to get wrong.
    bool https = SUCCEEDED(uri->GetSchemeName(&scheme)) && scheme &&
                 CompareStringOrdinal(scheme, -1, L"https", -1, TRUE) == CSTR_EQUAL;
    bool ok = https && SUCCEEDED(uri->GetHost(&host)) && host && OutlookHost(host);
    if (scheme) SysFreeString(scheme);
    if (host) SysFreeString(host);
    uri->Release();
    return ok;
}

// Puts one value in the store, or takes it out when the value is empty. The caller has
// checked the key and the size.
void PutValue(const std::wstring& key, const std::wstring& value) {
    AcquireSRWLockExclusive(&g_storeLock);
    if (value.empty()) {
        g_store.erase(key);
        Wh_DeleteValue(key.c_str());
    } else {
        g_store[key] = value;
        Wh_SetStringValue(key.c_str(), value.c_str());
    }
    ReleaseSRWLockExclusive(&g_storeLock);
}

// ==== Sync with Office ====

// Skins for Office keeps its picks in choices-<SID>.ini in its own storage folder, beside
// this mod's. That file's [Choices] SyncOutlook=1 is the one switch both mods show. While
// it is on, a skin picked on Outlook's Skins tab becomes Office's shared pick (and open
// Word, Excel and PowerPoint windows are told to read it), and Office's shared pick becomes
// Outlook's the next time a window asks for the state. [Outlook] Present and Skin tell
// Office that Outlook is here and what it shows. The file and its folder are never
// created here: without Skins for Office, none of this does anything.
// The skin ids, in step with the page's SKINS table and Skins for Office's kSkins: a skin added to
// one list goes into all three.
constexpr std::wstring_view kSkinIds[] = {
    L"ae",           L"blue",          L"classic",      L"orchid",   L"frost",   L"paper",
    L"ink",          L"vintageblue",   L"vintagesilver", L"vintageblack", L"phosphor", L"neon",
    L"starship",     L"hazard",        L"orc",          L"terran",   L"eggplant", L"noir",
};
const std::wstring kSkinKey = L"olkt-skin";
constexpr wchar_t kOfficeWindowClass[] = L"OfficeSkinsChoices";
constexpr UINT kOfficeReread = WM_APP + 1;

bool KnownSkin(std::wstring_view id) {
    for (std::wstring_view known : kSkinIds) {
        if (id == known) return true;
    }
    return false;
}

std::wstring g_officeFiles[2];  // where Skins for Office's choices file can be, set at start

std::wstring UserSid() {
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) return {};
    DWORD size = 0;
    GetTokenInformation(token, TokenUser, nullptr, 0, &size);
    std::vector<BYTE> buffer(size ? size : 1);
    std::wstring sid;
    LPWSTR text = nullptr;
    if (size && GetTokenInformation(token, TokenUser, buffer.data(), size, &size) &&
        ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(buffer.data())->User.Sid, &text)) {
        sid = text;
        LocalFree(text);
    }
    CloseHandle(token);
    return sid;
}

// `storage` is this mod's own storage folder; Skins for Office's sits beside it, under
// its plain id or, for a local build, its local@ one.
void FindOfficeFiles(std::wstring storage) {
    std::wstring sid = UserSid();
    while (!storage.empty() && (storage.back() == L'\\' || storage.back() == L'/')) storage.pop_back();
    size_t slash = storage.find_last_of(L"\\/");
    if (sid.empty() || slash == std::wstring::npos) return;
    std::wstring parent = storage.substr(0, slash + 1);
    g_officeFiles[0] = parent + L"office-skins\\choices-" + sid + L".ini";
    g_officeFiles[1] = parent + L"local@office-skins\\choices-" + sid + L".ini";
}

bool FileTime(const std::wstring& file, FILETIME& time) {
    WIN32_FILE_ATTRIBUTE_DATA data;
    if (file.empty() || !GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &data) ||
        (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
        return false;
    }
    time = data.ftLastWriteTime;
    return true;
}

bool FileExists(const std::wstring& file) {
    FILETIME time;
    return FileTime(file, time);
}

// [Office] Started in a choices file: the decimal 64-bit FILETIME Skins for Office wrote at
// its last start, read whole (digits only, no overflow), else 0.
unsigned long long OfficeStarted(const std::wstring& file) {
    wchar_t buffer[64] = {};
    GetPrivateProfileStringW(L"Office", L"Started", L"", buffer, 64, file.c_str());
    std::wstring_view text(buffer);
    if (text.empty() || text.size() > 20) return 0;
    unsigned long long value = 0;
    for (wchar_t c : text) {
        if (c < L'0' || c > L'9') return 0;
        unsigned digit = c - L'0';
        if (value > (~0ULL - digit) / 10) return 0;
        value = value * 10 + digit;
    }
    return value;
}

// The choices file in use, or empty when there is none. The folder whose file has the larger
// [Office] Started is the Office build running now (Skins for Office writes it at every start).
// Without a valid Started in either: the folder with the newer targets.ini (Office writes it
// beside its choices file and Outlook never does, but it is only rewritten on a cache miss, so
// it is the weaker sign); only when neither folder has a targets.ini, the choices file written last.
std::wstring OfficeFile() {
    std::wstring best, bestTarget, bestStarted;
    FILETIME bestTime = {}, bestTargetTime = {};
    unsigned long long startedMax = 0;
    for (const std::wstring& file : g_officeFiles) {
        size_t slash = file.find_last_of(L'\\');
        FILETIME time, targetTime;
        if (slash != std::wstring::npos && FileTime(file.substr(0, slash + 1) + L"targets.ini", targetTime) &&
            (bestTarget.empty() || CompareFileTime(&targetTime, &bestTargetTime) > 0)) {
            bestTarget = file;
            bestTargetTime = targetTime;
        }
        if (FileTime(file, time) && (best.empty() || CompareFileTime(&time, &bestTime) > 0)) {
            best = file;
            bestTime = time;
        }
        unsigned long long started = OfficeStarted(file);
        if (started > startedMax) {
            startedMax = started;
            bestStarted = file;
        }
    }
    if (!bestStarted.empty()) return bestStarted;
    if (!bestTarget.empty()) return FileExists(bestTarget) ? bestTarget : std::wstring();
    return best;
}

std::wstring IniString(const std::wstring& file, PCWSTR section, PCWSTR key) {
    wchar_t buffer[64] = {};
    GetPrivateProfileStringW(section, key, L"", buffer, 64, file.c_str());
    return buffer;
}

bool IniFlag(const std::wstring& file, PCWSTR section, PCWSTR key) {
    // As Office reads it: the whole value must be a decimal number, else 0.
    std::wstring text = IniString(file, section, key);
    size_t at = !text.empty() && text[0] == L'-' ? 1 : 0;
    if (at >= text.size()) return false;
    bool nonzero = false;
    for (; at < text.size(); ++at) {
        if (text[at] < L'0' || text[at] > L'9') return false;
        nonzero = nonzero || text[at] != L'0';
    }
    return nonzero;
}

void IniWrite(const std::wstring& file, PCWSTR section, PCWSTR key, const std::wstring& value) {
    WritePrivateProfileStringW(section, key, value.c_str(), file.c_str());
}

bool WindowsLight() {
    DWORD value = 1, size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) != ERROR_SUCCESS) {
        return true;
    }
    return value != 0;
}

// Office's shared skin as Skins for Office reads it: a skin id, or "none" for no skin.
std::wstring OfficeSkin(const std::wstring& file) {
    bool autoLightDark = IniFlag(file, L"Choices", L"AutoLightDark");
    bool light = autoLightDark && WindowsLight();
    std::wstring id = IniString(file, L"Choices", !autoLightDark ? L"Skin" : light ? L"LightSkin" : L"DarkSkin");
    if (id == L"none" || KnownSkin(id)) return id;
    return light ? L"blue" : L"ae";
}

std::wstring SkinSetting() {
    AcquireSRWLockShared(&g_scriptLock);
    std::wstring setting = g_skinSetting;
    ReleaseSRWLockShared(&g_scriptLock);
    return setting;
}

// One string field of the page's skin pick, {"id":"...","setting":"..."}. False when it is
// missing or holds an escape, which no skin id or setting value the mod offers does.
bool PickField(std::wstring_view pick, std::wstring_view name, std::wstring& out) {
    std::wstring tag = L"\"" + std::wstring(name) + L"\":\"";
    size_t at = pick.find(tag);
    if (at == std::wstring_view::npos) return false;
    at += tag.size();
    size_t end = pick.find(L'"', at);
    if (end == std::wstring_view::npos) return false;
    out = pick.substr(at, end - at);
    return out.find(L'\\') == std::wstring::npos;
}

// Outlook's skin as the page shows it (chosenSkin in the page script): the tab's pick while
// the setting it was made under is still the current one, otherwise the setting's. Empty
// for Outlook's own colors.
std::wstring OutlookSkin(const std::wstring& pick, const std::wstring& setting) {
    std::wstring id, pickedUnder;
    if (PickField(pick, L"id", id) && PickField(pick, L"setting", pickedUnder) && pickedUnder == setting &&
        (id.empty() || KnownSkin(id))) {
        return id;
    }
    return KnownSkin(setting) ? setting : L"";
}

std::wstring CurrentOutlookSkin() {
    std::wstring setting = SkinSetting(), pick;
    AcquireSRWLockShared(&g_storeLock);
    auto it = g_store.find(kSkinKey);
    if (it != g_store.end()) pick = it->second;
    ReleaseSRWLockShared(&g_storeLock);
    return OutlookSkin(pick, setting);
}

// The file [Outlook] was last written to, so a file that shows up later (Office started after
// Outlook, or a different build) gets the section too.
SRWLOCK g_publishedLock = SRWLOCK_INIT;
std::wstring g_publishedFile;

void WriteOutlookSection(const std::wstring& file) {
    if (!FileExists(file)) return;  // never recreate a file Office removed
    IniWrite(file, L"Outlook", L"Present", L"1");
    IniWrite(file, L"Outlook", L"Skin", CurrentOutlookSkin());
    AcquireSRWLockExclusive(&g_publishedLock);
    g_publishedFile = file;
    ReleaseSRWLockExclusive(&g_publishedLock);
}

// Turning the mod off takes [Outlook] out of every choices file it may have written, so Skins for
// Office stops offering Office and Outlook and reads sync as off. Not run when Outlook exits:
// Windhawk does not unload mods then, so the section stays while the mod is merely closed.
void NotifyOffice();
void RemoveOutlookSections() {
    bool removed = false;
    for (const std::wstring& file : g_officeFiles) {
        if (!FileExists(file)) continue;  // never create a file
        WritePrivateProfileStringW(L"Outlook", nullptr, nullptr, file.c_str());
        removed = true;
    }
    if (removed) NotifyOffice();
}

#ifdef OLKT_SYNC_TEST
int g_officeNotified = 0;  // the test counts instead of posting to real Office windows
#endif

// Open Word, Excel and PowerPoint windows each have a hidden window of this class, and read
// the choices file again when it gets this message.
void NotifyOffice() {
#ifdef OLKT_SYNC_TEST
    ++g_officeNotified;
#else
    for (HWND window = nullptr; (window = FindWindowExW(nullptr, window, kOfficeWindowClass, nullptr));) {
        PostMessageW(window, kOfficeReread, 0, 0);
    }
#endif
}

// On each ask: a file that [Outlook] has not been written to yet gets it, and Office is told.
void PublishToNewFile(const std::wstring& file) {
    if (file.empty()) return;
    AcquireSRWLockShared(&g_publishedLock);
    bool same = file == g_publishedFile;
    ReleaseSRWLockShared(&g_publishedLock);
    if (same) return;
    WriteOutlookSection(file);
    NotifyOffice();
}

// Outlook's skin becomes Office's shared pick: Skin, and with Auto light and dark on, the
// pick for the mode Windows apps are in now.
void GiveSkinToOffice(const std::wstring& file) {
    if (!FileExists(file)) return;
    std::wstring id = CurrentOutlookSkin();
    std::wstring value = id.empty() ? L"none" : id;
    IniWrite(file, L"Choices", L"Skin", value);
    if (IniFlag(file, L"Choices", L"AutoLightDark")) {
        IniWrite(file, L"Choices", WindowsLight() ? L"LightSkin" : L"DarkSkin", value);
    }
    NotifyOffice();
}

// Office's shared pick becomes Outlook's, stored as a pick on the Skins tab is.
void TakeSkinFromOffice(const std::wstring& file) {
    std::wstring office = OfficeSkin(file);
    std::wstring id = office == L"none" ? L"" : office;
    if (id == CurrentOutlookSkin()) return;
    PutValue(kSkinKey, L"{\"id\":" + JsonString(id.c_str()) + L",\"setting\":" + JsonString(SkinSetting().c_str()) + L"}");
    WriteOutlookSection(file);
}

// After Outlook's skin changed here: a pick on the tab, or a new "skin" setting.
void SkinChanged() {
    std::wstring file = OfficeFile();
    if (file.empty()) return;
    WriteOutlookSection(file);
    if (IniFlag(file, L"Choices", L"SyncOutlook")) GiveSkinToOffice(file);
}

// Before a state answer, so the answer carries Office's pick.
void SyncBeforeAnswer(const std::wstring& file) {
    if (!file.empty() && IniFlag(file, L"Choices", L"SyncOutlook")) TakeSkinFromOffice(file);
}

// The Sync with Office button: "on-outlook" turns sync on with Outlook's skin for both,
// "on-office" with Office's, "off" turns it off. Anything else is ignored.
void SetOfficeSync(std::wstring_view value) {
    bool outlook = value == L"on-outlook", office = value == L"on-office";
    if (!outlook && !office && value != L"off") return;
    std::wstring file = OfficeFile();
    if (file.empty() || !FileExists(file)) return;
    IniWrite(file, L"Choices", L"SyncOutlook", outlook || office ? L"1" : L"0");
    if (outlook) {
        GiveSkinToOffice(file);
        return;
    }
    if (office) TakeSkinFromOffice(file);
    NotifyOffice();  // Office's Skins tab shows the switch too
}

// The "skin" setting as last seen, in Windhawk's own storage and not in kStoreKeys, so the page
// never sees it. It tells a setting changed while Outlook was closed even when no pick was saved.
constexpr PCWSTR kLastSettingKey = L"olkt-last-skin-setting";

#ifdef OLKT_SYNC_TEST
std::wstring g_testLastSetting;  // the test has no Windhawk storage
#endif

bool LoadLastSetting(std::wstring& out) {
#ifdef OLKT_SYNC_TEST
    out = g_testLastSetting;
    return !out.empty();
#else
    wchar_t buffer[256] = {};
    if (!Wh_GetStringValue(kLastSettingKey, buffer, 256) || !buffer[0]) return false;
    out = buffer;
    return true;
#endif
}

void SaveLastSetting(const std::wstring& setting) {
#ifdef OLKT_SYNC_TEST
    g_testLastSetting = setting;
#else
    if (!setting.empty()) Wh_SetStringValue(kLastSettingKey, setting.c_str());
#endif
}

// At mod start. A "skin" setting changed while Outlook was closed counts as a new pick (as in
// Wh_ModSettingsChanged), found two ways: the saved tab pick was made under another setting, or
// the setting differs from the one last seen (which also covers no saved pick). Either way the
// setting's skin becomes the pick, goes to Office when sync is on, and is not replaced by Office's
// skin on the first ask. With no setting seen before, only the baseline is recorded. Then
// Office is told that Outlook is here and what it shows.
void OfficeAtStart() {
    std::wstring pick, pickedUnder, last;
    AcquireSRWLockShared(&g_storeLock);
    auto it = g_store.find(kSkinKey);
    if (it != g_store.end()) pick = it->second;
    ReleaseSRWLockShared(&g_storeLock);
    std::wstring setting = SkinSetting();
    bool stale = (PickField(pick, L"setting", pickedUnder) && pickedUnder != setting) ||
                 (LoadLastSetting(last) && last != setting);
    SaveLastSetting(setting);
    if (stale) {
        std::wstring id = KnownSkin(setting) ? setting : std::wstring();
        PutValue(kSkinKey, L"{\"id\":" + JsonString(id.c_str()) + L",\"setting\":" + JsonString(setting.c_str()) + L"}");
    }
    std::wstring file = OfficeFile();
    if (file.empty()) return;
    WriteOutlookSection(file);
    if (stale && IniFlag(file, L"Choices", L"SyncOutlook")) GiveSkinToOffice(file);
    NotifyOffice();
}

// For the page: whether Skins for Office is there, whether sync is on, and Office's skin.
std::wstring OfficeJson(const std::wstring& file) {
    if (file.empty()) return L"{\"found\":false,\"sync\":false,\"skin\":\"none\"}";
    return std::wstring(L"{\"found\":true,\"sync\":") + (IniFlag(file, L"Choices", L"SyncOutlook") ? L"true" : L"false") +
           L",\"skin\":" + JsonString(OfficeSkin(file).c_str()) + L"}";
}

// Writes the saved state. The caller has already checked who sent the message.
void StoreValue(std::wstring_view name, std::wstring_view text) {
    std::wstring key(name), value(text);
    // Only the mod's own keys, and nothing big enough to bloat the registry.
    bool known = false;
    for (PCWSTR k : kStoreKeys) known = known || key == k;
    if (!known || value.size() > kStoreMaxWriteChars) return;
    PutValue(key, value);
    if (key == kSkinKey) SkinChanged();
}

// A line the page sent, once the sender has been vouched for:
//   olkt-get <key>                 asks for the saved state, answered on the same channel
//   olkt-set <key> <name> <value>  writes one value; an empty value deletes it. The name
//                                  olkt-office-sync sets the Sync with Office switch
// Every line carries the key from the script, so a page that never saw the script is
// turned away even on an Outlook host. Outlook's own messages are JSON and never match.
void HandleMessage(IUnknown* sender, PCWSTR text) {
    static constexpr std::wstring_view kGet = L"olkt-get\n";
    static constexpr std::wstring_view kSet = L"olkt-set\n";
    static_assert(kGet.size() == kSet.size());
    std::wstring_view message(text);
    bool get = message.starts_with(kGet);
    bool set = message.starts_with(kSet);
    if (!get && !set) return;
    message.remove_prefix(kGet.size());
    size_t line = message.find(L'\n');
    std::wstring_view key = line == std::wstring_view::npos ? message : message.substr(0, line);
    if (g_key.empty() || key != g_key) return;
    if (set) {
        if (line == std::wstring_view::npos) return;
        message.remove_prefix(line + 1);
        size_t name = message.find(L'\n');
        if (name == std::wstring_view::npos) return;
        // Not a stored value: the Sync with Office switch, which lives in Office's file.
        if (message.substr(0, name) == L"olkt-office-sync") {
            SetOfficeSync(message.substr(name + 1));
            return;
        }
        // Stored only. Another open window takes it up by asking, when it is shown or
        // focused or the pointer or a drag comes into it.
        StoreValue(message.substr(0, name), message.substr(name + 1));
        return;
    }
    std::wstring officeFile = OfficeFile();  // once, so the sync and the answer use the same file
    PublishToNewFile(officeFile);
    SyncBeforeAnswer(officeFile);
    std::wstring answer = L"olkt-state\n" + StateJson(CurrentConfig(), OfficeJson(officeFile));
    using Post_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
    reinterpret_cast<Post_t>(Slot(sender, kWebView_PostWebMessageAsString))(sender, answer.c_str());
}

class MessageReceived final : public IUnknown {
    std::atomic<ULONG> refs_{1};

   public:
    MessageReceived() { ++g_liveObjects; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_WebMessageReceived)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) {
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(IUnknown* sender, IUnknown* args) {
        using GetString_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPWSTR*);
        LPWSTR source = nullptr;
        if (FAILED(reinterpret_cast<GetString_t>(Slot(args, kArgs_GetSource))(args, &source)) || !source) {
            return S_OK;
        }
        bool trusted = FromOutlook(source);
        CoTaskMemFree(source);
        if (!trusted) return S_OK;
        LPWSTR text = nullptr;
        // Not a string message (Outlook posts objects): nothing of ours.
        if (FAILED(reinterpret_cast<GetString_t>(Slot(args, kArgs_TryGetWebMessageAsString))(args, &text)) || !text) {
            return S_OK;
        }
        HandleMessage(sender, text);
        CoTaskMemFree(text);
        return S_OK;
    }
};

// ==== the WebViews our script is in ====

// One per live Outlook window, so disabling the mod can take the script out again
// instead of leaving it running until Outlook restarts. `controller` is kept as an
// identity only, never called, so it holds no reference and no window alive.
struct PageView {
    IUnknown* webview;
    void* controller;
    HWND window;
    DWORD thread;  // the WebView's own thread: its window may be destroyed before unload
    std::wstring scriptId;
    EventToken token;
};

SRWLOCK g_viewsLock = SRWLOCK_INIT;
std::vector<PageView> g_views;

void ReleaseView(const PageView& view, bool removeScript);

void AddView(IUnknown* webview, void* controller, HWND window, PCWSTR scriptId) {
    // The teardown has already run for the windows it knew about, and this one arrived
    // too late to be on that list. Undo it here instead, on the thread it belongs to,
    // rather than leave a half-modded window behind.
    if (g_unloading) {
        PageView late{webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", EventToken{}};
        webview->AddRef();  // ReleaseView drops it again
        ReleaseView(late, true);
        return;
    }
    MessageReceived* handler = new MessageReceived();
    EventToken token{};
    using Add_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown*, EventToken*);
    HRESULT hr = reinterpret_cast<Add_t>(Slot(webview, kWebView_AddWebMessageReceived))(webview, handler, &token);
    handler->Release();
    if (FAILED(hr)) Wh_Log(L"add_WebMessageReceived failed: 0x%08X", hr);
    webview->AddRef();
    AcquireSRWLockExclusive(&g_viewsLock);
    // Checked again under the lock: the teardown may have started while the handler was
    // being registered, in which case this view would never be torn down.
    if (g_unloading) {
        ReleaseSRWLockExclusive(&g_viewsLock);
        ReleaseView({webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", token}, true);
        return;
    }
    g_views.push_back({webview, controller, window, GetCurrentThreadId(), scriptId ? scriptId : L"", token});
    ReleaseSRWLockExclusive(&g_viewsLock);
}

// Lets go of one WebView on its own thread: the script comes off, what is already on
// the page is undone, and the message handler goes with it.
void ReleaseView(const PageView& view, bool removeScript) {
    using RemoveScript_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR);
    using Execute_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
    using RemoveMessage_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, EventToken);
    if (removeScript) {
        if (!view.scriptId.empty()) {
            reinterpret_cast<RemoveScript_t>(Slot(view.webview, kWebView_RemoveScriptOnDocumentCreated))(
                view.webview, view.scriptId.c_str());
        }
        reinterpret_cast<Execute_t>(Slot(view.webview, kWebView_ExecuteScript))(
            view.webview, L"window.__olkt && window.__olkt.remove(true)", nullptr);
    }
    if (view.token.value) {
        reinterpret_cast<RemoveMessage_t>(Slot(view.webview, kWebView_RemoveWebMessageReceived))(view.webview,
                                                                                                 view.token);
    }
    view.webview->Release();
}

// Completion handler for AddScriptToExecuteOnDocumentCreated. Holds back Outlook's
// controller handler until the script is registered, because Outlook navigates from
// that handler and the window's first document must already get the script.
class ScriptAdded final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    std::atomic<bool> forwarded_{false};
    IUnknown* outlook_;
    IUnknown* controller_;
    IUnknown* webview_;
    void* controllerKey_;
    HWND window_;

   public:
    ScriptAdded(IUnknown* outlook, IUnknown* controller, IUnknown* webview, void* controllerKey, HWND window)
        : outlook_(outlook), controller_(controller), webview_(webview), controllerKey_(controllerKey), window_(window) {
        outlook_->AddRef();
        controller_->AddRef();
        webview_->AddRef();
        ++g_liveObjects;
    }
    // Hands Outlook its controller, once only.
    void ForwardOnce() {
        if (!forwarded_.exchange(true)) Forward(outlook_, S_OK, controller_);
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, kIID_ScriptAdded)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) {
            ForwardOnce();  // dropped without a completion: Outlook still gets its window
            outlook_->Release();
            controller_->Release();
            webview_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, LPCWSTR id) {
        if (FAILED(hr)) {
            Wh_Log(L"Page script not added: hr=0x%08X", hr);
        } else {
            AddView(webview_, controllerKey_, window_, id);
        }
        ForwardOnce();
        return S_OK;
    }
};

// Stands in for Outlook's completion handler. `handle` gets the result and Outlook's
// handler, and is responsible for passing the result on to it.
using Handle_t = HRESULT (*)(HRESULT hr, IUnknown* result, IUnknown* outlook);

class WrappedHandler final : public IUnknown {
    std::atomic<ULONG> refs_{1};
    GUID iid_;
    IUnknown* inner_;
    Handle_t handle_;

   public:
    WrappedHandler(REFIID iid, IUnknown* inner, Handle_t handle) : iid_(iid), inner_(inner), handle_(handle) {
        inner_->AddRef();
        ++g_liveObjects;
    }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void** out) override {
        if (IsEqualGUID(iid, kIID_IUnknown) || IsEqualGUID(iid, iid_)) {
            *out = this;
            AddRef();
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs_; }
    ULONG STDMETHODCALLTYPE Release() override {
        ULONG n = --refs_;
        if (!n) {
            inner_->Release();
            delete this;
            --g_liveObjects;
        }
        return n;
    }
    virtual HRESULT STDMETHODCALLTYPE Invoke(HRESULT hr, IUnknown* result) { return handle_(hr, result, inner_); }
};

// Set while one of our controller hooks runs, so an implementation that calls
// another hooked method internally is wrapped only once.
thread_local int g_inCreate = 0;

using ControllerClose_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*);
ControllerClose_t ControllerClose_Original;

// Outlook closes a window's controller when the window goes. Dropping our reference
// here keeps the mod from holding dead WebViews alive for the rest of the session.
HRESULT STDMETHODCALLTYPE ControllerClose_Hook(IUnknown* controller) {
    PageView view{};
    bool found = false;
    AcquireSRWLockExclusive(&g_viewsLock);
    for (auto it = g_views.begin(); it != g_views.end(); ++it) {
        if (it->controller == controller) {
            view = *it;
            found = true;
            g_views.erase(it);
            break;
        }
    }
    ReleaseSRWLockExclusive(&g_viewsLock);
    // Close is called on the WebView's own thread, so this is the right place for it.
    if (found) ReleaseView(view, false);
    return ControllerClose_Original(controller);
}

std::atomic<bool> g_controllerHooked{false};

// Controllers share one vtable, so this hook covers every window Outlook opens.
void HookControllerClose(IUnknown* controller) {
    if (g_controllerHooked.exchange(true)) return;
    Wh_SetFunctionHook(Slot(controller, kController_Close), (void*)ControllerClose_Hook,
                       (void**)&ControllerClose_Original);
    Wh_ApplyHookOperations();
    Wh_Log(L"Controller Close hooked");
}

// Adds the page script to each new WebView, then hands Outlook its controller once
// the script is registered (ScriptAdded). Any failure hands it over at once.
HRESULT OnController(HRESULT result_hr, IUnknown* result, IUnknown* outlook) {
    if (FAILED(result_hr) || !result) return Forward(outlook, result_hr, result);
    // Being taken out: hand Outlook its window untouched. This is the only place that
    // keeps a window from being half modded, because by the time the script completion
    // comes back the script has already run on the window's first document.
    if (g_unloading) return Forward(outlook, result_hr, result);
    IUnknown* controller = nullptr;
    if (FAILED(result->QueryInterface(kIID_Controller, (void**)&controller))) {
        Wh_Log(L"Controller interface missing");
        return Forward(outlook, result_hr, result);
    }
    IUnknown* webview = nullptr;
    using Get_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, IUnknown**);
    HRESULT hr = reinterpret_cast<Get_t>(Slot(controller, kController_GetCoreWebView2))(controller, &webview);
    // The window the WebView lives in: taking the script out again later has to happen
    // on that window's own thread.
    HWND window = nullptr;
    using GetWindow_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND*);
    reinterpret_cast<GetWindow_t>(Slot(controller, kController_GetParentWindow))(controller, &window);
    HookControllerClose(controller);
    void* controllerKey = controller;
    controller->Release();
    if (FAILED(hr) || !webview) {
        Wh_Log(L"get_CoreWebView2 failed: 0x%08X", hr);
        return Forward(outlook, result_hr, result);
    }
    AcquireSRWLockShared(&g_scriptLock);
    std::wstring script = g_script;
    ReleaseSRWLockShared(&g_scriptLock);
    auto* done = new ScriptAdded(outlook, result, webview, controllerKey, window);
    using Add_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, LPCWSTR, IUnknown*);
    hr = reinterpret_cast<Add_t>(Slot(webview, kWebView_AddScriptOnDocumentCreated))(webview, script.c_str(), done);
    webview->Release();
    Wh_Log(L"New WebView: AddScriptToExecuteOnDocumentCreated hr=0x%08X", hr);
    if (FAILED(hr)) done->ForwardOnce();  // no completion will come
    done->Release();
    return S_OK;
}

using CreateController_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND, IUnknown*);
using CreateControllerOpt_t = HRESULT(STDMETHODCALLTYPE*)(IUnknown*, HWND, IUnknown*, IUnknown*);
CreateController_t CreateController_Original;
CreateController_t CreateComposition_Original;
CreateControllerOpt_t CreateControllerOpt_Original;
CreateControllerOpt_t CreateCompositionOpt_Original;

HRESULT CallWrapped(REFIID iid, IUnknown* handler, auto call) {
    ++g_inCreate;
    IUnknown* h = handler;
    if (h && g_inCreate == 1) {
        h = new WrappedHandler(iid, handler, OnController);
    } else if (h) {
        h->AddRef();
    }
    HRESULT hr = call(h);
    if (h) h->Release();
    --g_inCreate;
    return hr;
}

HRESULT STDMETHODCALLTYPE CreateController_Hook(IUnknown* env, HWND parent, IUnknown* handler) {
    return CallWrapped(kIID_ControllerCompleted, handler,
                       [&](IUnknown* h) { return CreateController_Original(env, parent, h); });
}

HRESULT STDMETHODCALLTYPE CreateComposition_Hook(IUnknown* env, HWND parent, IUnknown* handler) {
    return CallWrapped(kIID_CompositionCompleted, handler,
                       [&](IUnknown* h) { return CreateComposition_Original(env, parent, h); });
}

HRESULT STDMETHODCALLTYPE CreateControllerOpt_Hook(IUnknown* env, HWND parent, IUnknown* opts, IUnknown* handler) {
    return CallWrapped(kIID_ControllerCompleted, handler,
                       [&](IUnknown* h) { return CreateControllerOpt_Original(env, parent, opts, h); });
}

HRESULT STDMETHODCALLTYPE CreateCompositionOpt_Hook(IUnknown* env, HWND parent, IUnknown* opts, IUnknown* handler) {
    return CallWrapped(kIID_CompositionCompleted, handler,
                       [&](IUnknown* h) { return CreateCompositionOpt_Original(env, parent, opts, h); });
}

std::atomic<bool> g_envMethodsHooked{false};

// The environment's methods live in the WebView2 runtime and are shared by every
// environment, so hooking them once covers every window Outlook opens.
void HookEnvironment(IUnknown* env) {
    if (g_envMethodsHooked.exchange(true)) return;
    Wh_SetFunctionHook(Slot(env, kEnv_CreateController), (void*)CreateController_Hook, (void**)&CreateController_Original);
    IUnknown* env3 = nullptr;
    if (SUCCEEDED(env->QueryInterface(kIID_Env3, (void**)&env3))) {
        Wh_SetFunctionHook(Slot(env3, kEnv3_CreateCompositionController), (void*)CreateComposition_Hook,
                           (void**)&CreateComposition_Original);
        env3->Release();
    }
    IUnknown* env10 = nullptr;
    if (SUCCEEDED(env->QueryInterface(kIID_Env10, (void**)&env10))) {
        Wh_SetFunctionHook(Slot(env10, kEnv10_CreateControllerWithOptions), (void*)CreateControllerOpt_Hook,
                           (void**)&CreateControllerOpt_Original);
        Wh_SetFunctionHook(Slot(env10, kEnv10_CreateCompositionControllerWithOptions), (void*)CreateCompositionOpt_Hook,
                           (void**)&CreateCompositionOpt_Original);
        env10->Release();
    }
    Wh_ApplyHookOperations();
    Wh_Log(L"Environment methods hooked");
}

HRESULT OnEnvironment(HRESULT hr, IUnknown* env, IUnknown* outlook) {
    if (SUCCEEDED(hr) && env) HookEnvironment(env);
    return Forward(outlook, hr, env);
}

using CreateEnv_t = HRESULT(WINAPI*)(PCWSTR, PCWSTR, IUnknown*, IUnknown*);
CreateEnv_t CreateEnv_Original;

HRESULT WINAPI CreateEnv_Hook(PCWSTR browserFolder, PCWSTR userDataFolder, IUnknown* options, IUnknown* handler) {
    if (!handler) return CreateEnv_Original(browserFolder, userDataFolder, options, handler);
    auto* wrapped = new WrappedHandler(kIID_EnvCompleted, handler, OnEnvironment);
    HRESULT hr = CreateEnv_Original(browserFolder, userDataFolder, options, wrapped);
    wrapped->Release();
    return hr;
}

std::atomic<bool> g_loaderHooked{false};

bool HookLoader(bool apply) {
    HMODULE loader = GetModuleHandleW(L"WebView2Loader.dll");
    if (!loader || g_loaderHooked.exchange(true)) return false;
    void* target = (void*)GetProcAddress(loader, "CreateCoreWebView2EnvironmentWithOptions");
    if (!target) {
        Wh_Log(L"CreateCoreWebView2EnvironmentWithOptions not exported");
        return false;
    }
    Wh_SetFunctionHook(target, (void*)CreateEnv_Hook, (void**)&CreateEnv_Original);
    if (apply) Wh_ApplyHookOperations();
    Wh_Log(L"WebView2Loader hooked");
    return true;
}

using LoadLibraryExW_t = HMODULE(WINAPI*)(LPCWSTR, HANDLE, DWORD);
LoadLibraryExW_t LoadLibraryExW_Original;

// WebView2Loader.dll can arrive as a dependency of another DLL, so check after every load.
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR name, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(name, file, flags);
    if (module && !g_loaderHooked) HookLoader(true);
    return module;
}

// ==== unload ====

// WebView2 objects answer only on the thread that made them, so the teardown is sent
// to each window's own thread, the way Windhawk's taskbar mods do it.
using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

struct RunFromWindowThreadParam {
    RunFromWindowThreadProc_t proc;
    PVOID param;
};

UINT g_runFromWindowThreadMessage;

LRESULT CALLBACK CallWndProcForRunFromWindowThread(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION) {
        const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
        if (cwp->message == g_runFromWindowThreadMessage) {
            auto* param = (RunFromWindowThreadParam*)cwp->lParam;
            param->proc(param->param);
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

// A plain send, the way Windhawk's own mods do it: it is dispatched as soon as the
// target thread pumps in any way, so the teardown always completes rather than being
// abandoned half way, which is what lets the module unload cleanly.
bool RunOnThread(DWORD thread, HWND window, RunFromWindowThreadProc_t proc, PVOID procParam) {
    if (!thread || !window) return false;
    if (thread == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }
    HHOOK hook = SetWindowsHookEx(WH_CALLWNDPROC, CallWndProcForRunFromWindowThread, nullptr, thread);
    if (!hook) return false;
    RunFromWindowThreadParam parcel{proc, procParam};
    SendMessage(window, g_runFromWindowThreadMessage, 0, (LPARAM)&parcel);
    UnhookWindowsHookEx(hook);
    return true;
}

struct FindWindowOnThread {
    DWORD thread;
    HWND found;
};

BOOL CALLBACK TakeFirstWindow(HWND window, LPARAM param) {
    auto* search = (FindWindowOnThread*)param;
    search->found = window;
    return FALSE;
}

// The view's own window may already be destroyed, through a close path the Close hook
// never saw. Any live window of the same thread will carry the message just as well.
bool RunForView(const PageView& view, RunFromWindowThreadProc_t proc, PVOID procParam) {
    DWORD thread = view.window ? GetWindowThreadProcessId(view.window, nullptr) : 0;
    if (thread) return RunOnThread(thread, view.window, proc, procParam);
    FindWindowOnThread search{view.thread, nullptr};
    EnumThreadWindows(view.thread, TakeFirstWindow, (LPARAM)&search);
    return RunOnThread(view.thread, search.found, proc, procParam);
}

void WINAPI ReleaseViewOnThread(PVOID param) {
    ReleaseView(*(const PageView*)param, true);
}

// Runs while the hooks are still in place, so every open Outlook window gives the script
// back before the DLL goes: the styling, the timers and the wrapped fetch all stop at
// once, with no restart needed.
void Wh_ModBeforeUninit() {
    g_unloading = true;
    AcquireSRWLockExclusive(&g_viewsLock);
    std::vector<PageView> views;
    views.swap(g_views);
    ReleaseSRWLockExclusive(&g_viewsLock);  // released before any send, or the UI thread deadlocks
    for (const PageView& view : views) {
        if (RunForView(view, ReleaseViewOnThread, (PVOID)&view)) continue;
        // Nothing of that thread is left to carry the message, so the window it belonged
        // to is gone and there is nothing to take the script out of.
        Wh_Log(L"No window left on a WebView's thread; nothing to undo there");
    }
}

BOOL Wh_ModInit() {
    g_runFromWindowThreadMessage = RegisterWindowMessage(L"Windhawk_RunFromWindowThread_outlook-refined");
    MakeKey();
    LoadStore();
    BuildScript();
    wchar_t storage[MAX_PATH] = {};
    size_t chars = Wh_GetModStoragePath(storage, MAX_PATH);
    if (chars && chars < MAX_PATH) FindOfficeFiles(std::wstring(storage, chars));
    OfficeAtStart();
    if (HookLoader(false)) return TRUE;
    HMODULE kernelBase = GetModuleHandleW(L"kernelbase.dll");
    void* target = kernelBase ? (void*)GetProcAddress(kernelBase, "LoadLibraryExW") : nullptr;
    if (!target) return FALSE;
    Wh_SetFunctionHook(target, (void*)LoadLibraryExW_Hook, (void**)&LoadLibraryExW_Original);
    return TRUE;
}

void Wh_ModSettingsChanged() {
    std::wstring skin = SkinSetting();
    BuildScript();
    // A new Skin setting replaces the tab's pick, so it counts as a pick for Office too.
    if (SkinSetting() != skin) {
        SaveLastSetting(SkinSetting());
        SkinChanged();
    }
}

// Runs after Windhawk has removed the hooks, so no new handlers appear. Waits up to
// two minutes for WebView2 to release the ones it still holds before the DLL unloads.
void Wh_ModUninit() {
    RemoveOutlookSections();
    // Every view was torn down on its own thread above, so what is left is completion
    // handlers for windows that were being created during the disable. WebView2 lets
    // those go as soon as it finishes them, and the DLL must not be unmapped first.
    for (int i = 0; i < 2400 && g_liveObjects > 0; ++i) Sleep(50);
    if (g_liveObjects > 0) Wh_Log(L"WebView2 still holds %d handlers after two minutes", g_liveObjects.load());
}
