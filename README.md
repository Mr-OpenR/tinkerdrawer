# Tinkerdrawer

A drawer full of small tools, written in [Blood](https://blood-lang.org).

446 everyday tools for text, tables, code, design, files, calculations and privacy, in one small program for
Windows, Linux and macOS. Use them in a window, as commands, or let an AI agent use them. There is no account,
and no tool uses the internet: the program never asks Blood for network access, so code that goes online does not compile.

![The Change case tool in Tinkerdrawer's window](docs/window.png)

## Get it

Take the file for your system from [Releases](https://github.com/Mr-OpenR/tinkerdrawer/releases).

| System | Start it |
|---|---|
| Windows 10 or 11, 64-bit | Unpack the ZIP and open `Tinkerdrawer Window.exe`. In a terminal, use `tinkerdrawer.exe`. |
| Linux, 64-bit Intel or AMD | Unpack it and run `./tinkerdrawer`. Keep `libwgpu_native.so` beside it. It needs a Vulkan driver, and the libraries for Wayland, XCB, xkbcommon, FreeType, HarfBuzz and Fontconfig, which most desktops have. Built on Ubuntu 24.04. |
| macOS 15 or newer, Apple Silicon | Unpack it and open `Tinkerdrawer.app`. |

The downloads are not signed by Microsoft or Apple, so both systems warn the first time. On a Mac, allow it
under System Settings → Privacy & Security. `SHA256SUMS.txt` lets you check a download.

## Use it as commands

```sh
tinkerdrawer find csv duplicates       # look for a tool
tinkerdrawer show loan                 # what a tool needs
tinkerdrawer word-count "one two"      # run it
tinkerdrawer csv-to-json --file people.csv --json
```

## Use it from an AI agent

`tinkerdrawer mcp` serves the tools over MCP. **Settings** in the window has buttons that copy the command for
Claude Code, the settings for other apps, and a skill file. An agent that uses it can read any file you can read.

## What it promises

- Your originals are never changed, and new files never replace old ones.
- Opening a ZIP is all or nothing. Unsafe names, damaged data, and tiny ZIPs that would fill the disk are refused.
- Locked files use Argon2id and AES-256-GCM. The file format is the one Complete Blood Work uses.
- Decrypted files and new private keys can be opened only by you. If a drive cannot do that, the tool says so.

Blood is pre-alpha and its cryptography has not been audited by anyone independent. Do not make a locked
copy the only copy of something you cannot lose.

## Known limits

- Files cannot be dragged into the window. Copy them in your file manager and press **Paste**, type the path, or press **Choose…**.
- The very first start on Linux can show an empty window for a few seconds. Later starts are quick.
- On Linux there is no **Choose…** button, and pictures cannot be copied. QR codes are saved to Downloads.
- Text boxes are edited line by line and show the first 200 lines. All of the text is used.
- A copied password stays on the clipboard until you copy something else. Windows and macOS are asked to keep
  it out of clipboard histories. Linux has no way to ask.
- One ZIP can hold up to 1 GB, and file dates are not kept.
- On Windows the processor draws the window, because Blood's window library tears on some computers with two graphics cards.
  Set `BLOOD_UI_FORCE_WARP=0` to use the graphics card.
- Stopping a command with Ctrl+C can leave a hidden `.tinkerdrawer-….tmp` file behind.

Tools for pictures, PDF, video, sound and screen recording are planned, in that order.

## Build it

Install Blood 0.0.27 and what its [window library needs](https://github.com/anomalyco/blood/tree/v0.0.27/pkg/ui#readme), then:

```sh
blood test
blood build --release -o build/tinkerdrawer
```

On Windows, do this in the "x64 Native Tools" prompt of Visual Studio Build Tools, with LLVM installed. The
[build workflow](.github/workflows/build.yml) does the same for all three systems on every change.
[docs/design.md](docs/design.md) explains how the program is put together.

## Credit

Tinkerdrawer is a new project based on [Complete Blood Work](https://github.com/misbahsy/complete-blood-work), a
Mac app under the MIT License. Many tools, their wording and the locked-file format come from there. It is not
made or endorsed by the people behind Complete Blood Work or Blood.

[MIT License](LICENSE). The licences of what is built in are in [licenses](licenses).
