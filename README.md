# Outlook Refined

A [Windhawk](https://windhawk.net) mod for the new Outlook for Windows (`olk.exe`). It gives the
folder pane groups that fold, puts an agenda and a month grid under your folders, tidies the
calendar and the reading pane, and makes printing a message print the message instead of the
whole window.

Everything happens inside Outlook's own page. The mod restyles Outlook's elements and adds a few
of its own; it never moves one of Outlook's, so Outlook keeps behaving as it did. Each tweak
stands alone: if an Outlook update breaks one, the rest keep working.

![Outlook cycling through its skins](docs/skins-hero-v1.webp)

![The folder pane with grouped favorites, per-account compose buttons, a month grid and the
agenda](docs/folder-pane.png)

## What it changes

**Folder pane.** Favorites gather into groups that fold, with a count on a folded group.
Right-click a group header for its menu; drag a favorite to move it, or Shift+right-click it to
rename it or move it into a group. Pattern groups fill themselves from Favorites: the Outgoing group collects
each account's Drafts, Sent and Outbox, and the Junk group each Junk Email folder, once that folder is a
favorite (right-click it in its account tree and choose Add to Favorites). Each account can get a
compose button that starts a new message from that account, and a short label that replaces the
address Outlook appends to folder names; a shared mailbox takes a label the same way, by its
address. Any folder can take a color, shared mailboxes' folders too, which Outlook itself does
not offer: Shift+right-click the folder, choose Color... and pick from Outlook's own 15 folder
colors, each drawn in its light or dark shade to match the theme (Automatic gives back
Outlook's). The pane can be dragged wider, the account trees fold
under one heading, and accounts reorder by dragging.

<p><img src="docs/folder-colors-dark.png" width="380" alt="The Color menu on a folder in the dark theme, with Outlook's 15 folder colors">
<img src="docs/folder-colors-light.png" width="380" alt="The same menu in the light theme, each color in its light shade"></p>

**Agenda.** Today and the next few days from every account's calendar sit at the bottom of the
folder pane, each event in its calendar's color, with Outlook's own event icons, a marker on
repeating events and a join button for online meetings. Above the feed, a month grid shades
each day by how many hours are booked; its arrows browse other months and a day opens its
events. The agenda and the month grid start off: turn them on in the mod's Settings tab in
Windhawk, and they appear the next time you switch to Outlook.

**Other inbox.** Optionally, the newest conversations from an inbox's Other tab sit below the
Focused list, drawn from Outlook's own list rows so they match it exactly. A button beside the
tabs switches back to Outlook's own arrangement.

![The Other inbox card below the Focused list](docs/other-inbox.png)

**Calendar.** One row per account instead of one shared row, compact time zone columns, start
and end times on event tiles, and overlapping events cascaded rather than squeezed, with larger
pile-ups merged into a single tile that opens the group.

![One row per account, compact time zone columns, times on tiles and overlapping events merged
into one tile](docs/calendar.png)

**Reading pane.** To and Cc share one line that expands when clicked, the blocked-content bar
shrinks to a chip, and the message body stops at a readable width. The ribbon loses the row of
group names under its buttons.

![The reading pane with To and Cc on one line and a compact blocked-content
bar](docs/reading-pane.png)

**Snooze.** Outlook's snooze menus, in a message's right-click menu and on the ribbon, offer
Later today, Tomorrow AM (9 AM), Tomorrow PM (1 PM), This weekend (Saturday 9 AM), Next Monday
and Next Tuesday (9 AM), and Choose a date. Later today shows while Outlook offers it, times
follow Outlook's 12 or 24-hour clock, and a choice a week out shows its date (This weekend on a
Saturday is the next one). Each choice is handed to Outlook's own snooze code
inside the page, so the message is snoozed exactly as Outlook's own presets do it, and the mod
sends nothing itself.

**Skins.** A Skins tab on the ribbon, beside Home, View and Help, recolors the whole window in
one of 18 skins, the same ones as the [Skins for Office](https://windhawk.net/mods/office-skins)
mod: Everyday (Analytic Endeavors, Blue Hills, Classic Gray, Midnight Orchid, Arctic Frost, Graph
Paper, High Contrast Ink), Vintage (Blue, Silver and Black, after Office 2007) and Fun (Phosphor
Terminal, Neon Grid, Starship Console, Hazard Suit, Orc Hall, Terran Console, and two after the 1990s and 2000s Windows color schemes: Eggplant and Noir). Outlook's grays take
the skin's colors and its blues the skin's accent, so every pane, menu and dialog follows. Every skin
comes in a light and a dark version, the second made from the first by flipping each color's
lightness, and Outlook's own Light, Dark or Use system setting picks which one shows. Default goes back to Outlook's own. The Skin setting picks one too, for when
an Outlook update moves the ribbon; a pick on the tab is kept until that setting changes.

![The Skins tab open, picking one skin after another](docs/skins-tab-v1.webp)

**Sync with Office.** With the [Skins for Office](https://windhawk.net/mods/office-skins) mod
1.2.0 or later installed, the Skins tab ends with a Sync with Office button (two arrows, under Sync). It is
one switch shared by both mods (in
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

**From, another account.** Picking an address from another account in a draft's From menu
moves the draft to that account in the same window, instead of opening a blank message. The
recipients, subject and text stay; the new account's signature goes in; a reply or forward
keeps its thread. This uses Outlook's own built-in switch, which Microsoft ships turned off, and
the mod turns it on only for that one choice. The old draft in the first account goes to Deleted
Items once the new draft is saved, and so does the copy of the original that Outlook puts in the
new account's Drafts for a reply; each is moved only after checking it sits in Drafts. If your organization doesn't allow items to move between
accounts, Outlook opens a new message as before, and the recipients, subject and the text you
wrote are carried into it (not the quoted original or attachments; the old draft stays put).

**Print.** Printing a message prints the message: the folder pane, message list, ribbon and
buttons go, panes that scroll are released so nothing is cut off at the visible edge, text is
black on white even when Outlook is in dark mode, quoted replies can be lightened or dropped,
pictures and tables are never split across two pages, and anything too wide for the page is
scaled to fit.

![The same message printed: panes and buttons gone, black on white, the thread history
grayed](docs/print.png)

## Requirements

The last of these catches people out, so check it before you file a bug:

- The new Outlook for Windows (`olk.exe`), the one built on WebView2. Classic Outlook and the
  Microsoft Store "Mail" app are different programs, and this mod does not touch them.
- Windhawk 1.4 or newer.
- Restart Outlook after enabling the mod; windows that are already open never see it. A changed
  setting reaches each open window the next time you switch to it.

## Install

From the Windhawk store: find "Outlook Refined", install, restart Outlook.

By hand: open Windhawk, choose Create new mod, replace the editor's contents with
[`mods/outlook-refined.wh.cpp`](mods/outlook-refined.wh.cpp), compile, exit editing mode, then
restart Outlook.

By script, with no editor: from an elevated PowerShell, run
[`scripts/install-mod.ps1`](scripts/install-mod.ps1). It compiles with Windhawk's own compiler and
writes what the Compile Mod button writes, taking the source from this repository or, where the
repository is not present, from GitHub. Add `-DryRun` to compile and report without writing
anything, which needs no administrator rights.

To move a working installation to another machine along with its settings, run
[`scripts/make-handoff.ps1`](scripts/make-handoff.ps1) on the machine that has it. That builds a
folder holding the installer, the mod, your settings and a note with the one command to run.

## Settings

| Setting | Default | What it does |
| --- | --- | --- |
| Favorites groups | on | Groups that fold, starting with Outgoing and Junk |
| Hidden favorites | empty | Favorite folder names to leave out |
| Compose buttons | empty | One button per account; a new message starts from that account |
| Account labels | empty | Short names that replace the address in folder names; shared mailboxes too |
| Primary account address | empty | Leave empty to detect it |
| Accounts heading | Accounts | Heading that folds every account tree |
| Hide account trees | off | Favorites only |
| Hide "Add account" | off | |
| Resizable folder pane | on | Drag its right edge; double-click to reset |
| Folder pane width | 0 | 0 keeps Outlook's width |
| Agenda | off | The feed under the folder tree; reads your calendar through Outlook's session |
| Agenda days | 3 | Days it lists, today included |
| Month grid | off | Days shaded by hours booked; same source as the agenda |
| Other inbox under Focused | off | The Other card below the Focused list |
| Calendar, one row per account | on | |
| Calendar pane width | 180 | 0 keeps Outlook's width |
| Calendar, compact time zones | on | |
| Calendar, times on tiles | on | |
| Calendar, overlapping events | cascade and merge | Outlook's layout, cascade, or cascade and merge |
| Merge at | 3 | Overlapping events before they become one tile |
| Reading pane, To and Cc on one line | on | Click the line to expand it |
| Reading pane, compact blocked-content bar | on | |
| Reading pane, body width | 90ch | A CSS width, or empty for Outlook's own |
| Ribbon, hide group names | on | |
| Snooze choices | on | Later today, Tomorrow AM and PM, This weekend, Next Monday and Tuesday |
| Skin | Default | Outlook's own colors, or one of the 18 skins (the Skins tab picks one too) |
| Switch From in place | on | Another account in a draft's From menu keeps the same window; the old draft goes to Deleted Items |
| Print, compact header | on | Drops the avatar and action buttons |
| Print, fit to the page width | only when too wide | Never, only when too wide, or always |
| Print, keep pictures and tables whole | on | |
| Print, quoted replies | lighten | Show, lighten, or hide the thread history |

## Editing inside Outlook

Groups, renames, folds, account order, folder colors, pane width and the Other card's on/off
state are edited in Outlook itself, not in the settings. They are saved in Windhawk's own storage
for this mod, under the names `olkt-favorites`, `olkt-account-order`, `olkt-folds`,
`olkt-folder-colors`, `olkt-pane-width`, `olkt-agenda-height`, `olkt-other-height`,
`olkt-other-split` and `olkt-other-folds`, so removing
the mod removes them too. Anything an earlier version left in Outlook's local storage is moved
across the first time this version runs. Drag a favorite onto another favorite to put it just
above or below that one, or onto a group header: its upper half puts it above the group, its
lower half first inside it. Shift+right-click a favorite for its menu. Dragging a favorite
you can place moves it within Favorites, so to move the folder itself into another folder, drag
it in its account tree instead. Favorites that the Outgoing and Junk groups collect keep
Outlook's own drag.

Other Outlook windows that are already open pick up such a change as soon as you move into them.

## Privacy

The mod runs only inside Outlook's own pages: the script checks the host first and stops at
once anywhere else, so an add-in dialog on a third-party site is left untouched. It opens no
ports, collects nothing, and brings nothing of its own down from the network: every asset it
draws with is in the mod file. It reads your account addresses from Outlook's own storage, to
label the folder tree. It calls Outlook's mail service when the agenda, month grid or Other card
is on, and after each From switch, as described below. With those three and Switch From in place
off it makes no request at all.

The agenda, the month grid and the Other inbox card need your calendar and your inbox, and they
get them from Outlook's own mail service, the same one the window beside them is already using.
When Outlook calls that service, the mod keeps the authorization header Outlook sent, per
mailbox, in the page's memory, and reuses it to ask the same service for the next few days of
events or the newest Other conversations. Nothing is stored, written to disk, logged or sent
anywhere Outlook was not already talking to, no credentials are read or copied, and the headers
are not reachable from the page: the code that holds them exposes only a method that sends a
request. All three are off until you turn them on. While they are on, the agenda and month grid
refresh every five minutes and the Other card every two.

Switch From in place is on by default, and it is the one feature that changes what is in your
mailbox. After you pick another account in a draft's From menu, it uses the same service to find
the new draft (up to 20 checks, one a second), checks that the old draft and, for a reply,
Outlook's copy of the original in the new account each sit in that account's Drafts folder, and
moves those up to two items to Deleted Items, where they can be recovered. Turn off Switch From in
place and the mod makes none of these calls; with it and the three above off, the mod makes no
request at all.

## Known limits

None of these break anything, but each one looks like a bug if it arrives unannounced:

- Category colors are read once per mailbox per session, from the same payload Outlook loads
  them from. A category you add or recolor while Outlook is running keeps its old color in the
  agenda until the next restart.
- An account's events show up once Outlook has made its first call for that account in this
  session, usually within a few seconds of starting. Until then the agenda says which account it
  is still waiting for.
- Outlook's parts, folders, messages and events are read from Outlook's own data, so the mod
  works in any display language and with a 24-hour clock. A few things still read English
  words: the compact blocked-content bar knows only Outlook's English notice; print knows only
  reply headers written in English ("From:", "Sent:"), which follow the sender's language, and
  only the English "+2 others" recipient chip; "Hide 'Add account'" on its own finds that row by
  its English name; and the agenda hides only the English "Microsoft Teams meeting" location.
  The mod's own menus and labels are in English.
- The snooze choices appear in the right-click Snooze menu and in the ribbon's Snooze menu while
  it acts on the message list. A message open in a window or tab of its own may keep Outlook's
  own presets, and both menus do if an Outlook update moves the code the choices rely on.
- Switching From in place works between the accounts signed in to Outlook. A draft that started
  in a shared mailbox moves too, but its old copy stays in that mailbox's Drafts. A forward keeps
  Outlook's copy of the original in the new account's Drafts until it is sent, since Outlook may
  still read the forwarded content from it.
- Microsoft updates Outlook often. A tweak that leans on something they move will stop working
  on its own, and only that tweak: the mod changes nothing in Outlook itself.

## Uninstall

Disable the mod in Windhawk. Open Outlook windows give the script back at once: the styling
goes, the timers stop and Outlook's own fetch is put back, with no restart needed. The choices
made inside Outlook live in Windhawk's storage for this mod and go when the mod is removed.

## Credits

By [Analytic Endeavors](https://analyticendeavors.com). MIT licensed; see
[LICENSE](LICENSE). Issues and pull requests are welcome in this repository.
