# Frostbound · Snow Bros

A C++17 and SFML 2.6 platformer built for an object-oriented programming final project. Freeze enemies, push snowballs across platforms and collect gems in ten stages. Play solo or share a keyboard with a second player.

![The opening ice stage](docs/screenshots/ice.jpg)

| Main menu | Level 5 |
| --- | --- |
| ![Animated menu with game options](docs/screenshots/menu.jpg) | ![First boss in the stone arena](docs/screenshots/boss.jpg) |

### Level 10

![Final boss encounter](docs/screenshots/finale.jpg)

These screenshots came from the running Linux build. The developer level selector was used to visit the two bosses directly.

## Start a game

Press **Enter** at the title screen. Use the arrow keys and **Enter** to choose **Start New Game**. On the login screen, select **Go to Sign Up**. Use **Tab** or the arrow keys to move between fields, then register, sign in and select a mode. Press **Enter** or **Space** to skip the intro.

> **Local profiles only.** Use a fictional name and a disposable game password without spaces. The game stores profile passwords as plain text in `users.txt`. Keep this file and `leaderboard.txt` local. Both are excluded from Git.

| Action | Solo | Co-op P1 | Co-op P2 |
| --- | --- | --- | --- |
| Move | ← / → | A / D | ← / → |
| Jump | ↑ | W | ↑ |
| Throw snow | Space | F | Space |
| Sprint | Left Shift | Left Shift | Right Shift |

Use **Esc** to pause and open the shop, leaderboard or save menu. **F1** toggles collision boxes.

## Build on Windows

1. Install CMake 3.18 or later with MinGW-w64. Make sure `cmake`, `g++` and `mingw32-make` are on PATH.
2. Download the [SFML 2.6.1 SDK](https://www.sfml-dev.org/download/sfml/2.6.1/) matching your compiler and architecture. Extract it to `C:\SFML-2.6.1` or set `SFML_ROOT` to the directory containing its `include`, `lib` and `bin` folders.
3. Extract the repository and double-click **play.bat**. It builds the game, unpacks the assets and starts the executable from the build folder.

## Build on Linux

Install a C++17 compiler, CMake 3.18+ and the SFML 2.6 development libraries. From the repository root, run

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
cd build
./Frostbound
```

For a custom SDK, add `-DSFML_DIR=/path/to/SFML/lib/cmake/SFML` to the first command. Make sure the shared libraries are available at runtime. Run from the executable directory so the game finds its textures and audio.

## Inside the project

- [src/main.cpp](src/main.cpp) contains the game loop, menus and class definitions. Enemy and Item inherit from Entity. TextureCache loads the animated screens one frame at a time.
- [assets](assets/) contains the graphics, font, music and animated backgrounds. [unpack.cmake](unpack.cmake) extracts all packs at build time. Keep every pack in place. The screen sequences use JPEG frames and larger music tracks use compressed mono Vorbis.
- For local testing, set the optional `FROST_DEV_CODE` environment variable before launch to enable the developer level selector. The selector stays locked by default.

The original archive lacked the final boss projectile frames and transformation sequences. This build uses a visible orb and the supplied idle poses as fallbacks. The original in-game Snow Bros title and third-party assets are retained for this private coursework project.
