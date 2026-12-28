<p align="center"><img src="assets/logo/logo.png" width="360" alt="VIModLoader"></p>

<p align="center">Runs PC mods for GTA VI on PS5, <b>as they are</b>.<br>
<a href="release/VImodloader-beta-0.33.elf">Download beta 0.33</a> · <a href="README.es.md">Español</a> · <a href="#buttons">Buttons</a> · <a href="https://github.com/flashierpeak/VIModLoader/issues/new?template=log.yml">Send your log</a> · <a href="#your-feedback-matters">Give feedback</a> · <a href="https://ko-fi.com/flashierpeak">Ko-fi</a></p>

**The goal of this project is to run every PC mod for GTA VI on PS5**, using the original `.asi` and `.dll` files, without rewriting or recompiling them. We are not there yet: this is a beta, and not all mods work. The ones we support today are [listed below](#supported-mods).

> [!WARNING]
> **This is a beta. Expect graphical issues, bugs and crashes.**
> - The game can close without warning. **Save first**, and keep a backup of your saves.
> - The console can shut down (kernel panic), mostly when you send the loader. It has started again normally every time so far, but you do this at your own risk.
> - Single player only. Do not go online with mods.

## What you need

- A jailbroken PS5 with an ELF loader listening on port 9021.
- Your own copy of GTA VI, in one of these versions:

| Game version | Firmware | Status |
|---|---|---|
| 01.003.001 | 14.42 | beta 0.33 was tested here, with the store copy |
| 01.002.001 | 13.42 | worked with earlier versions; 0.33 has not been tried on this console yet |

With any other game version the game opens without mods. Other firmwares have not been tried.

## Quick start

1. **Close the game** and restart the console if another version of the loader is running.
2. **Copy your mods** to `/data/GTAVI-MODS`, or to a `GTAVI-MODS` folder at the root of a USB drive. Copy the mod itself, not the zip or the whole download: see [which files to copy](#which-files-to-copy).
3. **Send [`VImodloader-beta-0.33.elf`](release/VImodloader-beta-0.33.elf)** to port 9021, with your payload sender or from a computer:
   ```sh
   nc -w 5 YOUR_PS5_IP 9021 < VImodloader-beta-0.33.elf
   ```
4. **Wait for the notice** «Mods ready. You can open the game now.» if you use vehicle models. They are converted once: 534 models take about 70 seconds.
5. **Open the game.** A notice lists the mods that are in. To open each one, see [buttons](#buttons).

The mods page opens in the console's browser when you send the loader. There you can turn mods on and off, install them and remove them, with the game closed.

The loader also adds a **VIModLoader shortcut** to that page in the console's Media section. It can take a few seconds to show up, and it only opens while the loader is running: it does not start it. If you delete it, the loader puts it back the next time you send it.

### Which files to copy

A PC mod usually comes as a zip that also has a Windows installer, licences and guides. You do not need those, and you do not need to run the installer. **Extract the zip on your computer, look inside for the `.asi` or `.dll`, and copy it together with the folder of the same name next to it**, if there is one.

**Example: Kerosene.** There is no separate download for the `.asi`. It is inside the zip, in the `mods` folder:

```
Kerosene-….zip
  install.bat, INSTALL.txt, licenses/ …    not needed
  mods/
    Kerosene.asi                           copy this
    Kerosene/                              and this
```

On the console it ends up like this:

```
/data/GTAVI-MODS/
  Kerosene.asi
  Kerosene/
```

**Mods with a `plugins`, `scripts` or `packages` folder** (VISE, SuperGTA, VI Emotes) are the exception: they need those folders together. Give each mod its own folder and copy everything into it, for example `/data/GTAVI-MODS/SuperGTA/` with `mods/` and `packages/` inside.

## Supported mods

Tested on a real console with the original files. **No mod is included**: get each one from its author, under its own terms.

| Mod | What works | Known gaps |
|---|---|---|
| **Kerosene** | menu, vehicles, people, weapons, spooner | not every option has been checked |
| **Homestead** | buying and furnishing houses, travel, garage, workshop, its row in Settings | sleeping and gym are off; no «For Sale» signs, phone app or own sound |
| **Fight Club VI** | full nights, with crowd and fights | lower frame rate; no cash prizes |
| **SuperGTA** (needs VISE) | flying, laser, punches | |
| **VI Emotes** (needs VISE) | emotes, alone and in a group | |
| **Real Vehicles Pack** | its 534 models | some models have faults they also have on PC |

**VISE** (`vise-luau.asi`) goes in the same folder. Mods written as Luau scripts need it, and the loader tells you if it is missing.

**Any other mod** may work, work in part, or crash the game. Nothing in the loader is written for one particular mod, so what we fix for one helps the rest. If you try one, [tell us how it went](#your-feedback-matters).

## Buttons

How to open each supported mod with the PS5 controller, once you are in the game and in control of your character. These are the mods' default buttons: if you changed them in a mod's settings, yours apply.

| Mod | How to open it |
|---|---|
| **Kerosene** | **R1 + D-pad left** |
| **Homestead** | Hold **L3 + R3** for a second or two, on foot. Also **touchpad + Options**, or its row in the pause menu's Settings |
| **SuperGTA** | **R1 + D-pad up**. The first time, its menu opens by itself |
| **VI Emotes** | Hold **D-pad left**, on foot |
| **Fight Club VI** | No button. After 10 PM in the game, go to one of its three places on the map and talk to Abel out front |
| **Real Vehicles Pack** | No button. Its models replace the game's vehicles |

L3 and R3 mean pressing the sticks in.

**Kerosene**

| Action | Buttons |
|---|---|
| Move, select, back | D-pad, ✕, ○ |
| Noclip | touchpad + L2 |
| Spooner | touchpad + ○ |

**Homestead**

| Action | Buttons |
|---|---|
| Move the pointer | slide a finger on the touchpad |
| Click, scroll | press the touchpad, slide two fingers |
| Edit your home | hold L3 + R3 inside a home you own |

**SuperGTA** (choose **Powers** in its menu first)

| Action | Buttons |
|---|---|
| Take off or land | R1 + L1 |
| Fly up, fly down | R2, L2 |
| Faster | R1 + L3, again for more speed |
| Launch | hold R1 + ✕ |
| Punch or throw | R1 + □ |
| Grab or let go | R1 + △ |
| Heat vision | hold R1 + R2 |

You can change them, and add the ones that have no button, in its menu under **Controller**. The **Keys** section is for a PC keyboard.

**VI Emotes** (while you hold D-pad left)

| Action | Buttons |
|---|---|
| Pick an emote | right stick, then let go of D-pad left |
| Change page | L1, R1 |
| People nearby join in, or stop | △ |
| Close without dancing | ○ |
| Stop everything | □ |

Walking also ends most emotes.

### Mods made for a keyboard

If a mod asks for a key that the controller does not have, **press and hold the touchpad, then press the button**:

| Key | Touchpad + | Key | Touchpad + | Key | Touchpad + |
|---|---|---|---|---|---|
| F1 | D-pad up | F6 | ○ | F11 | L2 |
| F2 | D-pad right | F7 | ✕ | F12 | R2 |
| F3 | D-pad down | F8 | □ | Insert | L3 |
| F4 | D-pad left | F9 | L1 | Home | R3 |
| F5 | △ | F10 | R1 | H | Options |

Other keys get a free button by themselves, and a notice tells you which one, for example «K = Touch+R3». Shortcuts with Ctrl, Alt or Shift do not work yet.

## Your feedback matters

We only have two consoles. **What you tell us is how this gets better**, and it decides which mods we work on next. Please [open an issue](../../issues/new/choose), even if everything went well:

- **A mod you tried:** its name and version, and whether it works, works in part or crashes.
- **A problem:** what you were doing, a photo or video if it is graphical, and the log.
- **A mod you want** to see supported.

Always include your firmware and game version. Mod authors are very welcome too.

## Support the project

VIModLoader is free and will stay free. If you enjoy it and want to help, you can [buy me a coffee on Ko-fi](https://ko-fi.com/flashierpeak). Feedback helps just as much.

## Something went wrong

- **«This version of the game is not supported»** on 14.42: some people get it even with 01.003.001. The game opens normally, without mods. We are looking into it and need logs from those consoles: [send yours here](https://github.com/flashierpeak/VIModLoader/issues/new?template=log.yml).
- Read `/data/GTAVI-MODS/VIModLoader.log`, and attach it when you report a problem, with your firmware, game version and mods. The log is still in Spanish.
- To find the mod at fault, turn off all but one.
- What mods save is in `/data/viceport/saves`.
- To change the loader, **restart the console** first. Replacing one that is running has shut the console down a few times.

## Build it yourself

You need macOS or Linux (only macOS has been tried), Python 3, LLVM 18 and [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk) from 18 December 2026 or later.

```sh
./dependencies.sh
make PS5_PAYLOAD_SDK=/path/to/ps5-payload-sdk
```

The result is in `out/consola/vimodloader/`. If LLVM is not where Homebrew puts it, add `LLVM=/path/to/llvm-18/bin`.

| Folder | What it is |
|---|---|
| `payload/` | the loader, the mods page and the model converter |
| `payload/blob/`, `host/` | the layer that goes into the game: menus, drawing, game functions |
| `port/` | what a mod expects around it: Windows, [ViceHook](https://github.com/0x000NULL/vicehook), [VISE](https://github.com/letilav0/vise) |
| `game/` | addresses of each supported game version |

## Licence

GPL-3.0: see [LICENSE](LICENSE). What comes from others is in [THIRD-PARTY.md](THIRD-PARTY.md). No game files are included. Not affiliated with Rockstar Games, Take-Two or Sony.
