<p align="center"><img src="assets/logo/logo.png" width="360" alt="VIModLoader"></p>

<p align="center">Runs PC mods for GTA VI on PS5, <b>as they are</b>.<br>
<a href="release/VImodloader-beta-0.33.elf">Download beta 0.33</a> · <a href="README.es.md">Español</a> · <a href="#your-feedback-matters">Give feedback</a> · <a href="https://ko-fi.com/flashierpeak">Ko-fi</a></p>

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
5. **Open the game.** A notice lists the mods that are in.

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

## Your feedback matters

We only have two consoles. **What you tell us is how this gets better**, and it decides which mods we work on next. Please [open an issue](../../issues/new/choose), even if everything went well:

- **A mod you tried:** its name and version, and whether it works, works in part or crashes.
- **A problem:** what you were doing, a photo or video if it is graphical, and the log.
- **A mod you want** to see supported.

Always include your firmware and game version. Mod authors are very welcome too.

## Support the project

VIModLoader is free and will stay free. If you enjoy it and want to help, you can [buy me a coffee on Ko-fi](https://ko-fi.com/flashierpeak). Feedback helps just as much.

## Something went wrong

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
