# Tinkerdrawer: design of the first release

**Why.** Complete Blood Work is a drawer full of small tools, but only for the Mac: 16,000 lines of
Objective-C do its file, picture, PDF and recording work. Tinkerdrawer brings the tools to Windows,
Linux and macOS from one Blood codebase.

## Goals

- One table of tools (`kit.blood`), shown in a window, on the command line and to AI agents over MCP.
- The same tools, answers and file formats on all three systems.
- Nothing uses the internet. `package.blood` leaves out the `.Net` capability, so the compiler checks it.
- Originals are never changed. New files never replace old ones.

## Not in this release

Pictures, PDF, video, sound, screenshots, recording, AI tools, a menu bar icon, global shortcuts and
"keep awake". They need code for each system and come later, in that order.

## Approaches

1. **Core first, all in Blood (chosen).** About 439 tools that need no system framework. Smallest thing
   that is the same everywhere.
2. Port everything at once. Needs a picture, PDF and video engine for two more systems before anyone
   can use anything.
3. Keep the Objective-C and add C++ and C beside it. Three programs to look after instead of one.

## How it is built

- `tools_*.blood` hold the tools. They get checked text in and give an `Out` back.
- `paths.blood` knows both kinds of path and is the only code that places new files.
- `files.blood`, `folders.blood` and `archive.blood` replace the Mac's file jobs.
- `clock.blood` uses `zones.blood`, a table made by `scripts/zones.mjs`, because Windows has no zone files.
- The window runs each tool in a second copy of the program (`run-json`), so a slow tool never freezes
  it and Cancel always works.
