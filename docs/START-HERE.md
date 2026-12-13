# Start here — the simple version

No jargon. Read this if you just want the thing to run and you are not a
programmer. If you are comfortable with Visual Studio and Unreal, read
[SETUP.md](SETUP.md) instead — it is the same thing with fewer words.

## First, the honest part

**This is not a game you can download and play.** It is the *source code* for a
game, reconstructed by studying the game's program file. To turn source code
into something you can run, your computer has to build it, and that needs a lot
of disk space, a lot of time, and two things that are not in this download.

If that sounds like more than you want to deal with, that is a completely
reasonable conclusion, and nothing here is broken.

## What you are missing and have to ask for

You need two pieces that are **not in this repository**, and cannot be:

1. **The engine.** This game uses a custom version of Unreal Engine. The normal
   one you get from the Epic Games Launcher will not work. The custom one can
   only be shared privately with people who have agreed to Epic's licence, so
   you have to ask the maintainer for it.
2. **The content.** All the art, sounds, levels and models — about 7 GB. It
   comes from the shipped game, not from here.

Without these two, the code will still build, but you get an empty world with
nothing in it.

## What you need on your PC

- **Windows 10 or 11**, 64-bit.
- **About 200 GB of free space.** Not a typo. The engine is enormous.
- **16 GB of RAM minimum**, 32 GB if you want a good time.
- **Visual Studio 2022** — the free Community edition is fine. This is the
  program that does the building.

## Step 1: Install Visual Studio properly

Download Visual Studio 2022 Community from Microsoft. During install it asks
which "workloads" you want. Tick these three boxes:

- Desktop development with C++
- Game development with C++
- .NET desktop development

If you miss these, nothing later will work, and the error messages will not tell
you why. If you already installed it without them, reopen the Visual Studio
Installer and click Modify.

## Step 2: Get the engine and build it

Ask the maintainer for access to the engine. Once you have it, open its folder
and double-click these two files, **in this order**, waiting for each to finish:

1. `Setup.bat` — downloads a lot of files. Slow.
2. `GenerateProjectFiles.bat` — quick.

Then open the `UE5.sln` file that appears, and build it. In Visual Studio, set
the dropdown boxes at the top to **Development Editor** and **Win64**, then use
**Build → Build Solution**.

**This takes one to several hours.** The fans will spin up. That is normal. Go
do something else. It is not frozen.

## Step 3: Point this project at that engine

Right-click `A2.uproject` in this folder and choose **Switch Unreal Engine
version**. Pick the engine folder you just built.

If "Switch Unreal Engine version" is not in the right-click menu, the engine did
not finish building, or it was never registered. Go back to step 2.

## Step 4: Add the content

Put the `Content` folder you were given directly inside this project folder, so
it sits next to the `Source` and `Config` folders. It should look like this:

```
A2Project/
  Config/
  Content/      <-- the one you added
  Source/
  A2.uproject
```

## Step 5: Build the game

Right-click `A2.uproject` → **Generate Visual Studio project files**. Wait.

Open the `A2.sln` file that appears. Set the dropdowns to **Development
Editor** and **Win64** again, then **Build → Build Solution**.

Shorter than step 2, but still long.

## Step 6: Open it

Double-click `A2.uproject`.

This game was made for VR headsets. It will open on a normal monitor so you can
look around the editor, but the actual game expects a headset.

## When something goes wrong

**"It says it can't find the engine version."**
Step 3 did not take. Redo it.

**"The editor opens but everything is empty."**
You are missing the `Content` folder, or you put it in the wrong place. See
step 4.

**"It opens and then just sits there for ages scanning things."**
A settings file got changed. Make sure you did not edit anything in the
`Config` folder.

**"Thousands of errors mentioning LNK2001."**
You are building against the normal Unreal Engine instead of the custom one.
See step 2 — this cannot be worked around.

**"Online features don't work."**
Correct, and intentional. The login keys were removed from this repo before it
was made public, because they belonged to the game's publisher and were not
ours to hand out. Everything offline works fine.

**"Git changed every single file as soon as I downloaded it."**
Your Git is set to rewrite line endings. Do not let it. This project is checked
against the original game byte for byte, and that check fails if anything
rewrites the files.

## A note on what this is

This is a preservation and study project: someone read the shipped game's
program file and wrote source code that matches what it does. It is not
official, it is not from the game's developers, and it is not a crack or a
pirated copy. You still need the real game's content files, which are not
provided here.
