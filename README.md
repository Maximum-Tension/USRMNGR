<p align="center">
 <img src="https://raw.githubusercontent.com/Maximum-Tension/USRMNGR/main/IMG/CONTENT.png" alt="CONTENT" style="width: 100%;"/>
</p>

**USRMNGR (User Manager)** is a Windows 7 style manager for local Windows accounts: users, NTFS permissions, network shares, printers, network connections, mail accounts, who-did-what logs and the computer itself (name, IP settings, Remote Desktop, time, SMB1), in one small exe built on **webview-c**.

Windows spreads this over `lusrmgr.msc`, the Security tab, Advanced Security Settings and Advanced Sharing, and Home editions do not even have the first one. I had a `.bat` that created a share user. This replaces it with a window: drag a folder in, drag a user onto it, done.

* **One exe.** The page is compiled in. Copy `bin\USRMNGR.exe` anywhere. It updates itself from the GitHub releases when it starts.
* **Drag and drop from Explorer.** The window runs as you, so Windows lets Explorer drop files into it.
* **One UAC prompt.** Changes go through an elevated copy of the same exe, over a named pipe.
* **Every permission change is backed up first.** Undo in the window, and the old permissions as text in `%ProgramData%\USRMNGR\acl_backup.log`.

<details>
  <summary><strong>Table of Contents</strong></summary>

- [Build](#build)
- [Updates](#updates)
- [What It Does](#what-it-does)
  - [Users](#users)
  - [Permissions](#permissions)
  - [Shares](#shares)
  - [Printers](#printers)
  - [Incoming Devices](#incoming-devices)
  - [Outgoing Devices](#outgoing-devices)
  - [Mail](#mail)
  - [Logs](#logs)
  - [Computer](#computer)
  - [Settings](#settings)
- [How It Works](#how-it-works)
  - [Without WebView2](#without-webview2)
- [Files](#files)
- [Licenses](#licenses)
- [Extras](#extras)

</details>

---

# Build

Everything it needs is in this folder: the webview-c library in `WEBVIEW\`, `html2c` in `TOOLS\`, the icon, manifest and version info in `RESOURCES\`. You need MinGW-w64 (64-bit) with `gcc` and `windres` on the PATH.

```bat
MAKE.bat
```

> **The result is `bin\USRMNGR.exe`.**
>
> **Set `DEBUG=1` at the top of `MAKE.bat` for F12 and right click > Inspect.**

For the 32-bit exe, set `MINGW32` at the top of `MAKE32.bat` to the `bin` folder of a 32-bit MinGW-w64 (i686), then:

```bat
MAKE32.bat
```

> **The result is `bin32\USRMNGR32.exe`.** It needs the 32-bit loader in `WEBVIEW\ms.webview2\x86\WebView2Loader.dll`.

The exe uses the Microsoft Edge WebView2 Runtime, which Windows 10 and 11 already have. Without it, it opens in Internet Explorer instead ([Without WebView2](#without-webview2)).

---

# Updates

> **USRMNGR only updates when you open it, before the window opens. Never while you work.**

First it asks GitHub for the latest release and reads the **SHA-256** GitHub gives for its `USRMNGR.exe` (`USRMNGR32.exe` for the 32-bit one). Then it hashes **its own EXE**. **Different hash = update.** So two releases on the same day work too.

1. **No update:** the window opens. Without internet it opens at once.
2. **Update:** it downloads `USRMNGR.exe` into `%TMP%` and checks its SHA-256 again. Wrong or missing: no update.
3. The running EXE **moves itself into `%TMP%`**, the new EXE takes its name and starts, and the old one closes.
4. The new EXE **deletes the old one from `%TMP%`** and opens the window.

`USRMNGR.exe -noupdate` doesn't look this time. A release with an older date is never installed, and an exe in `bin\` or `bin32\` next to the source code never updates itself.

To make a release: set the date in `RESOURCES\VERSIONINFO.rc` **and** `UPDATER_VERSION` in `MODULES\UPDATER.H` (`20.26.11.27`), build both exes, and upload them to a GitHub release whose tag starts with the same date, named exactly `USRMNGR.exe` and `USRMNGR32.exe`. **Not a draft, not a pre-release.**

---

# What It Does

## Users

| Action                | Notes                                                              |
| --------------------- | ------------------------------------------------------------------ |
| New user              | Name, password, options, groups, hide from the sign-in screen      |
| Properties            | Rename, full name, description, options, groups, unlock            |
| Set password          | A warning when it is your own account                              |
| Enable / Disable      | Your own account cannot be disabled from here                      |
| Delete                | The profile folder stays; your own account cannot be deleted       |

## Permissions

Drop a file or folder on the window (or type a path, or use File… / Folder…). Then drag an account from the left onto the list to give it access.

| Action                          | Notes                                                       |
| ------------------------------- | ----------------------------------------------------------- |
| Add / Edit / Remove             | One entry at a time, written back in Windows' own order     |
| Include inheritable permissions | Turning it off asks Copy or Remove, like Windows 7 did      |
| Change owner                    | Uses the backup, restore and take ownership privileges      |
| Replace all child permissions   | Every file and folder inside inherits from this one         |
| Undo last change                | Puts back the owner and permissions of before the change    |

Inherited entries are grey: change them on the folder they come from, or turn inheritance off.

## Shares

| Action             | Notes                                                                 |
| ------------------ | --------------------------------------------------------------------- |
| Share a folder     | One account, Full / Change / Read, SMB encryption, folder permission  |
| Access             | Add, change or remove who can connect                                 |
| Encrypt            | SMB 3 encryption on or off                                            |
| Folder permissions | Opens the folder on the Permissions tab                               |
| Stop sharing       | The folder and its files stay                                         |

After sharing, it shows the `cmdkey` and `net use` lines for the other PC. **It does not touch the firewall.**

## Printers

| Action                         | Notes                                                                 |
| ------------------------------ | --------------------------------------------------------------------- |
| Connect to a shared printer    | Three ways, see below; saves the other PC's user and password         |
| Share / Stop sharing           | The share name other computers see                                    |
| Remove                         | A local printer, or a connection to another PC's printer              |
| Set as default, Test page      | Windows' own test page                                                |
| Queue                          | Windows' print queue window                                           |
| Sharing for older Windows      | On the PC that shares: what Windows 11 turned off for Windows 7 and 8 |

**A Windows 11 PC sharing to a Windows 7 PC fails** with `0x00000709`, `0x00000040`, `0x0000011b`, "this operation is not supported" or "a print job could not be created". Two sides fix it:

* **On the PC that shares, Sharing for older Windows.** Named pipes for the spooler again (Windows 11 22H2 and later listen on TCP only), the spooler's remote endpoint, File and Printer Sharing in the firewall, and the LPD print service on TCP 515 (opened for the local network only). The spooler restarts. **"Allow clients without RPC privacy" fixes `0x0000011b`, but it lowers the protection Microsoft added after PrintNightmare.** Use it only on a network you trust.
* **On the PC that connects, Connect to a shared printer.** Windows' way asks the other PC for its driver, and that is what breaks between Windows 11 and Windows 7. So the other two ways use **this PC's own driver**: a local printer whose port is `\\HOST\Printer`, or an LPR port to the other PC's LPD service. Only the print jobs go over the network.

A driver for this PC comes from **Install from a folder** (the maker's `.inf`), **Search the web** (the model, this Windows and 32 or 64 bit) or **Windows' driver list** (the Add Printer wizard, with Windows Update). The other PC's driver is never copied over, because a Windows 11 driver often does not work on Windows 7.

## Incoming Devices

The computers using this PC's shares now, like `net session`: the computer's name (asked from it over NetBIOS), its address and MAC address, the user it signed in as, its open files, and how long it has been connected and idle.

**A user in red signed in with an administrator account of this PC.** When everyone connects to a server as Administrator, anyone can delete anyone's files. Give each person their own account on the Users tab.

**Disconnect** drops a computer, and **Close file** closes one file it has open. Both lose unsaved changes on that computer.

## Outgoing Devices

The servers this PC is connected to, like `net use`, with the user each connection signed in as, and the passwords Windows saved for them (`cmdkey`).

| Action             | Notes                                                                                 |
| ------------------ | ------------------------------------------------------------------------------------- |
| Connect            | A folder (or only `\\SERVER`) as another user, a drive letter, remember the password  |
| Disconnect         | One connection                                                                        |
| Sign out of server | Every connection to it, and its saved password                                        |
| Forget password    | One saved password                                                                    |

**Windows signs in to a server once, and uses that user for all of its folders.** Closing the Explorer window does not sign out, and Windows refuses a second user on the same server (error 1219). **Sign out of server** is the missing log off button. These run in the window itself, not in the administrator copy, because connections belong to the user who made them.

> **Started with "Run as administrator", the window does not see Explorer's connections:** Windows keeps a separate list for the administrator side. Start USRMNGR normally and the list matches Explorer. Opening a folder in Explorer without a drive letter may not make a connection that `net use` shows at all.

## Mail

The mail accounts of the Windows user in **classic Outlook** (2010 to 2021 and Microsoft 365's desktop Outlook), **Windows Live Mail** and **Thunderbird**: IMAP or POP3 in, SMTP out, with servers, ports, encryption (SSL/TLS, STARTTLS), user names, Secure Password Authentication and passwords. One list for all three, one editor for every account.

| Program           | Where it keeps the account                                | Passwords                             | New accounts         |
| ----------------- | --------------------------------------------------------- | ------------------------------------- | -------------------- |
| Outlook           | Its profile in the registry (`HKCU\...\Outlook\Profiles`) | Saved, encrypted for the Windows user | Outlook's Mail setup |
| Windows Live Mail | An `account{...}.oeaccount` file per account              | It asks for a changed one once        | The program          |
| Thunderbird       | `prefs.js` of every profile                               | It asks for a changed one once        | Made here            |

**The program must be closed while its settings are saved.** Each of them writes its own settings back when it closes, over anything changed while it was open. USRMNGR says when one is open and closes it on a click. The old file stays next to it as `.usrmngr.bak`. New Outlook and the Windows 10/11 Mail app keep their accounts in the cloud, where no other program can change them.

## Logs

Who did what, newest first, from three places:

* **USRMNGR's own log.** Every change made with USRMNGR: when, which Windows user, which command, on what. **Never a password.** It is in `%ProgramData%\USRMNGR\Logs\USRMNGR.log` (one JSON line each), only administrators can change it, and at its size limit it becomes `USRMNGR.old.log`.
* **Windows' Security log**, for what happens without USRMNGR: sign-ins and failed sign-ins (wrong password, no such user, locked), account and group changes, shares opened from other computers, and **files changed, deleted or opened in the shared folders, with the computer they came from**.
* **INWAY's events.** A PC with [INWAY](https://github.com/Maximum-Tension/INWAY) 20.26.12.14 or newer writes into Windows' Application log who controlled it, **from which computer and for how long**, wrong codes, bans and addresses refused by its `-allow` list. They show as **INWAY** in the Who column, and **INWAY connections** shows only them. Reading them needs no administrator.

Filter by period, by kind or by a name, file or computer. **Save as CSV** opens in Excel.

**Ignore…** hides an account, a folder, a computer or **a kind of event** (for example "Sign-in failed: no such user", everywhere or only from one computer) from then on: it is not shown and not written into USRMNGR's own log. **An ignored folder is not recorded by Windows either.** Windows can't reliably be told to skip one account (it never skips administrators), so an ignored account or event is only hidden (it stays in Windows' own Security log). **Services such as SQL Server are never recorded in the shared folders:** the audit entry is for people only (network, local and Remote Desktop sign-ins). Log settings lists what is ignored, and **Stop ignoring** takes it back.

**Log settings** turns Windows' auditing on or off, puts the audit entry on every shared folder (and on folders shared later with USRMNGR), sets the Security log's size, folder and what happens when it is full (overwrite, or keep it as a file), and saves a copy as `.evtx` for Event Viewer. Windows records nothing of this until it is turned on. **Opened files make many entries**, so "Changed and deleted files" is the usual choice.

> **Windows copies the audit entry down to every file of a shared folder, which takes a while in a big one.** USRMNGR does it in the background: the Logs page shows how many files are done, with a **Stop** button, and you can close USRMNGR meanwhile (its administrator helper finishes the job, then exits). Apply with nothing changed does not go through the files again.

## Computer

The computer itself, in group boxes like the Settings tab:

| Part                  | What it changes                                                                                       | Restart       |
| --------------------- | ----------------------------------------------------------------------------------------------------- | ------------- |
| This computer         | The name, the description other computers show next to it, the registered owner and organization      | The name only |
| Support information   | Company, model, phone, hours and website, under **Support** in Settings › System › About              | No            |
| Notice before sign-in | A title and a text everyone presses OK on before signing in, at the screen or with Remote Desktop     | No            |
| Remote Desktop        | On or off, Network Level Authentication, and Windows' own firewall group with it                      | No            |
| IP settings           | Each network adapter: DHCP or a fixed address, mask, gateway, and its DNS servers                     | No            |
| Time                  | The time zone (or Windows picking it itself) and the time server                                      | No            |
| Old devices (SMB1)    | SMB1 for old copiers and Windows XP/2000 machines: old devices connecting here, and this PC to them   | Yes           |

**The computer name is for the network, not the internet.** The internet only sees the router's public address. The name is what the other computers on the network see and connect by. A computer in a domain is renamed in System Properties, so the domain renames its account too.

**SMB1 is how WannaCry spread.** Turn on only the side a device needs, and off again when the device is gone. Windows 10 and 11 add and remove it as a Windows feature with DISM, which can take minutes: it runs in the background and the tab shows when it is done. Turning it on also stops Windows from removing it after 15 days unused. Vista and 7 use a registry value and a driver instead, and Windows XP shares only with SMB1.

**The time zone does not change the time server.** The zone only moves the clock by whole hours; the time itself comes from the time server. A computer in a domain takes its time from the domain.

The IP settings are changed with `netsh`, so Windows keeps them after a restart. **Restart now** shows when a change waits for a restart, and closes the open programs the way the Start menu does.

## Settings

| Setting                      | Notes                                                          |
| ---------------------------- | -------------------------------------------------------------- |
| Glass behind the frame       | The desktop blurred behind the window frame (Windows 10 1809+) |
| Dialogs in their own windows | They can be moved out of the main window                       |
| Language                     | Windows' language, English or Türkçe                           |
| Updates                      | Look for a new version at start, and **Check for updates**     |
| Developer console            | The page's devtools, like F12                                  |

**The window opens where it was closed, at the same size.** Maximized stays maximized; a place on a monitor that is gone moves to the main one.

**Check for updates only looks.** When there is a new version, **Restart and update** opens USRMNGR again, and it updates at that start. The settings are kept in `HKEY_CURRENT_USER\Software\Maximum Tension\USRMNGR`. The About tab has the version, the license, this repository and the help mail.

---

# How It Works

```text
USRMNGR.exe (you)              USRMNGR.exe --worker (administrator)
  window, page, drag and drop    NetUser*, NetLocalGroup*, NetShare*,
  usrmngr.call(...)  ---pipe-->  Get/SetNamedSecurityInfo, privileges,
                     <--JSON---  NetSession*, NetFile*, printers, firewall,
                                 audit policy, Security log, USRMNGR.log
  usrmngr.call("here.*")
    NetUse*, Cred*, printer connections, mail accounts, in the window itself
```

Windows blocks drag and drop from Explorer into an elevated window. So the window stays a normal process and starts a second copy of itself with "Run as administrator", once. Both ends check the other's process ID before trusting the pipe.

The dialogs open as windows of their own, so they can be moved out of the main window. The page moves the dialog into an empty page `window.open()` gives, in a transparent window `MODULES/POPUPS.H` makes; all of its code keeps running in the main page.

If the UAC prompt is answered "No", the window still reads everything and shows a yellow bar; changes fail until **Run as administrator…** is clicked. Starting the exe as administrator works too, but then Windows does not allow dropping files in.

## Without WebView2

**USRMNGR opens without WebView2 too.** When the WebView2 runtime is not installed (or its loader is broken), the window uses the Internet Explorer control instead of showing an error, on any Windows. webview-c translates the page's JavaScript for IE on the fly, so it is the same page and the same features, drawn by `frontend/classic.css` in the compact Windows 2000 look, inside a normal Windows frame. Glass, dialogs in their own windows and dropping files from Explorer need WebView2, so they are off there.

IE 10 and 11 lay the page out like WebView2. **IE 9 and older (Windows XP, Windows 2000, a Windows 7 that never got IE 10) have no flexbox:** there the parts stand under each other and the window scrolls. IE 6 and 7 also show no icons, as they can not read the pictures built into the page.

To see that window on a PC that has WebView2:

```sh
USRMNGR.exe -classic
```

For a problem in either window, `-debug` writes the web library's log to `USRMNGR_LOG.txt` next to the exe and turns on F12 (in the Internet Explorer window, webview-c's own console):

```sh
USRMNGR.exe -classic -debug
```

---

# Files

| File                       | What it is                                                            |
| -------------------------- | --------------------------------------------------------------------- |
| `main.c`                   | The window, the bindings, the Explorer drop handler                   |
| `MODULES/COMMON.H`         | JSON text, UTF-8, Windows error text, SIDs                            |
| `MODULES/USERS.H`          | Users and groups                                                      |
| `MODULES/ACL.H`            | NTFS permissions, backups and undo                                    |
| `MODULES/SHARES.H`         | Network shares                                                        |
| `MODULES/COMMANDS.H`       | The list of commands the page can call                                |
| `MODULES/WORKER.H`         | The elevated worker and its pipe                                      |
| `MODULES/POPUPS.H`         | The dialogs as windows of their own                                   |
| `MODULES/UPDATER.H`        | The auto updater's settings (`updater.c` next to it)                  |
| `MODULES/SETTINGS.H`       | The Settings tab, kept in the registry                                |
| `MODULES/NETWORK.H`        | Incoming and outgoing devices, and saved passwords                    |
| `MODULES/PRINTERS.H`       | Printers, drivers and the fixes for older Windows                     |
| `MODULES/MAIL.H`           | Mail accounts of Outlook, Windows Live Mail and Thunderbird           |
| `MODULES/LOGS.H`           | USRMNGR's own log, Windows' auditing, the Security log and INWAY      |
| `MODULES/COMPUTER.H`       | The computer tab: name, support, notice, RDP, IP, time and SMB1       |
| `frontend/`                | `index.html`, `style.css`, `lang.js`, `script.js` and 7.css           |
| `frontend/classic.css`     | The Windows 2000 look of the Internet Explorer window                 |
| `frontend/classic/`        | Its Windows 98 icons, built into `classic.css` as data URLs           |
| `frontend/lang.js`         | Every text of the page, in English and Turkish                        |
| `FRONTEND.H`               | The page as C strings, made by `MAKE.bat`                             |
| `WEBVIEW/`                 | The webview-c library, as it is used here (MIT; MemoryModule MPL 2.0) |
| `TOOLS/html2c.c`           | Turns the frontend files into C strings                               |
| `RESOURCES/app.rc`         | Icon, manifest, `icon.png` and the embedded WebView2 loader           |
| `RESOURCES/VERSIONINFO.rc` | The exe's details                                                     |
| `MAKE.bat`, `MAKE32.bat`   | Build the 64-bit and the 32-bit exe                                   |

---

# Licenses

**USRMNGR is MIT licensed** (see [`LICENSE`](LICENSE)). The parts it carries keep their own licenses, and their files stay next to them:

| Part                         | Where                                      | License                                              |
| ---------------------------- | ------------------------------------------ | ---------------------------------------------------- |
| webview-c                    | `WEBVIEW/`                                 | MIT (`WEBVIEW/LICENSE`)                              |
| MemoryModule (Joachim Bauch) | `WEBVIEW/MemoryModule.c`, `MEMORYMODULE.H` | MPL 2.0                                              |
| WebView2 SDK and loader      | `WEBVIEW/ms.webview2/`                     | Microsoft, BSD style (`WEBVIEW/ms.webview2/LICENSE`) |
| 7.css (Khang Nguyen Duy)     | `frontend/7.css`                           | MIT (`frontend/7.css.LICENSE`)                       |
| Auto updater (Teoman Deniz)  | `MODULES/updater.c`, `UPDATER.H`           | GPL-3.0, as written in its files                     |
| Windows 98 icons             | `frontend/classic/`                        | Microsoft's, from Windows 98                         |

> **`USRMNGR.exe` contains Microsoft's `WebView2Loader.dll`.** Its license asks for this notice:
>
> Copyright (C) Microsoft Corporation. All rights reserved. Redistribution and use in source and binary forms, with or without modification, are permitted provided that the conditions in `WEBVIEW/ms.webview2/LICENSE` are met. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES ARE DISCLAIMED.

---

# Extras

The Windows 7 look is **[7.css](https://github.com/khang-nd/7.css)** by Khang Nguyen Duy, included unchanged.

`bin\`, `bin32\` and `FRONTEND.H` are not in the repository: `MAKE.bat` and `MAKE32.bat` make them. The ready exes go in the **[Releases](https://github.com/Maximum-Tension/USRMNGR/releases/latest)**.

If something is wrong, open an issue: **[Issues](https://github.com/Maximum-Tension/USRMNGR/issues)**

© 2026 Teoman Deniz
