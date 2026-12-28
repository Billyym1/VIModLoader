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

A PC mod comes as a zip made for Windows. **The PS5 does not need all of it.** Do this with every mod:

1. **Extract the zip on your computer.** Do not copy the zip to the console (the only exception is the [Real Vehicles Pack](#real-vehicles-pack)).
2. **Ignore the installers:** `install.bat`, `INSTALL.cmd`, `.exe` and `.ps1` files, and `ViceHook.dll` or `xinput1_4.dll`. They are for PC, and VIModLoader already does that job.
3. **Copy the mod's files to `/data/GTAVI-MODS`**, by FTP or with a USB drive. Below you have exactly which ones.

> [!IMPORTANT]
> **Most mods are a file and a folder with the same name.** Copy both, side by side. With only the `.asi` or `.dll`, the mod may open but without its pictures, texts or data.

Pick your mod: [Kerosene](#kerosene) · [Homestead](#homestead) · [Fight Club VI](#fight-club-vi) · [VISE](#vise) · [SuperGTA](#supergta) · [VI Emotes](#vi-emotes) · [Real Vehicles Pack](#real-vehicles-pack) · [Any other mod](#any-other-mod)

The version in each title is the one we tested. Newer ones may work too, but their files can be arranged differently.

#### Kerosene

*Tested: 0.14.5-alpha.* Download `Kerosene-<version>-victory-darner.zip` from [its releases](https://github.com/ACDevkit/Kerosene/releases). There is no separate download for the `.asi`: it is inside the zip, in the `mods` folder.

```
Inside the zip                      On the console

install.bat, licenses/ …            (not needed)
mods/
  Kerosene.asi            ───►      /data/GTAVI-MODS/Kerosene.asi
  Kerosene/               ───►      /data/GTAVI-MODS/Kerosene/
```

If the menu opens but the Kerosene logo at the top is missing, you forgot the `Kerosene` folder.

#### Homestead

*Tested: 0.3.1.* Download `Homestead-<version>.zip` from [its releases](https://git.gtahub.st/seven/homestead/releases). Not the one that says `pengvin`, and not the installer.

```
Inside the zip                      On the console

homestead.dll             ───►      /data/GTAVI-MODS/homestead.dll
Homestead/                ───►      /data/GTAVI-MODS/Homestead/
```

The folder has more than 3,000 small files, so FTP takes a while. Wait until it finishes.

#### Fight Club VI

*Tested: 0.3.13-beta.* Download the zip from [its releases](https://github.com/eyedeuh/Fight-Club-VI/releases).

```
Inside the zip                      On the console

fight_club.dll            ───►      /data/GTAVI-MODS/fight_club.dll
FightClub/                ───►      /data/GTAVI-MODS/FightClub/
```

On the VIModLoader page, the `FightClub` folder appears separately and says «There is nothing here VIModLoader can use». That is normal: leave it there, the mod needs it.

#### VISE

*Tested: 1.1.0.* It does nothing on its own: **SuperGTA and VI Emotes need it.** Download `VISE-Runner-Bundle-<version>-windows-x64.zip` from [its releases](https://github.com/letilav0/VISE/releases). You only need **one file** from it. Create the folders `VISE` and `plugins` on the console yourself:

```
Inside the zip                      On the console

plugins/
  vise-luau.asi           ───►      /data/GTAVI-MODS/VISE/plugins/vise-luau.asi
everything else                     (not needed)
```

You only need it once, even if you use both mods.

#### SuperGTA

*Tested: 1.2.11. Needs [VISE](#vise).* Download the zip that says `without-VISE` from [its releases](https://github.com/iDannyMZ/SuperGTA/releases). Create a folder called `SuperGTA` on the console and put the two folders inside, whole:

```
Inside the zip                      On the console

INSTALL.cmd, setup/ …               (not needed)
mods/                     ───►      /data/GTAVI-MODS/SuperGTA/mods/
packages/                 ───►      /data/GTAVI-MODS/SuperGTA/packages/
```

#### VI Emotes

*Tested: 1.2.1. Needs [VISE](#vise).* Download it from [its releases](https://github.com/skicarver522/VI-Emotes/releases). Create a folder called `VI-Emotes` on the console and put the two folders inside, whole:

```
Inside the zip                      On the console

plugins/                  ───►      /data/GTAVI-MODS/VI-Emotes/plugins/
scripts/                  ───►      /data/GTAVI-MODS/VI-Emotes/scripts/
```

#### Real Vehicles Pack

*Tested: 1.0.0-wip.* This one is different: **copy the files just as you download them.** Do not join the two parts and do not extract the zip. Download these three from [its releases](https://github.com/Politohh/gta6-real-vehicles-pack/releases) (3.7 GB) and put them in a folder of their own:

```
Downloads                           On the console

levels.o6tail.part1       ───►      /data/GTAVI-MODS/Real Vehicles Pack/levels.o6tail.part1
levels.o6tail.part2       ───►      /data/GTAVI-MODS/Real Vehicles Pack/levels.o6tail.part2
pack-extras.zip           ───►      /data/GTAVI-MODS/Real Vehicles Pack/pack-extras.zip
```

With the game closed, the loader converts the vehicles once and shows the progress. Wait for «Mods ready. You can open the game now.»

#### Any other mod

Extract it and look for the `.asi` or `.dll` file with the mod's name:

- **There is a folder with the same name next to it:** copy both to `/data/GTAVI-MODS`, like Kerosene.
- **It has `plugins`, `scripts` or `packages` folders:** create a folder with the mod's name and put them inside, whole, like SuperGTA. It probably needs [VISE](#vise) too.
- **It only has an installer**, with no `.asi` or `.dll` inside: look for a manual download on the mod's page.

#### How it looks with everything

```
/data/GTAVI-MODS/
  Kerosene.asi
  Kerosene/
  homestead.dll
  Homestead/
  fight_club.dll
  FightClub/
  VISE/
    plugins/
      vise-luau.asi
  SuperGTA/
    mods/
    packages/
  VI-Emotes/
    plugins/
    scripts/
  Real Vehicles Pack/
    levels.o6tail.part1
    levels.o6tail.part2
    pack-extras.zip
```

You do not need them all. **Start with one**, check that it works, and then add the next.

**To check it:** open the VIModLoader page. Each mod you copied should be in the list, with its button on **On**. If the button says **Off**, press it once. If a mod is missing from the list, its files are in the wrong place.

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

**VISE** is needed by mods written as Luau scripts, and the loader tells you if it is missing. See [where to put it](#vise).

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
