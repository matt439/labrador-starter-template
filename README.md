# Labrador Starter Template

A GitHub template repository for starting a new C++20 2D game built on [Labrador](https://github.com/matt439/Labrador), pinned to **`v0.5.0`** via Git submodule at `external/labrador`.

## Quick start

1. Click **Use this template** on GitHub to create your own repository.
2. Clone your new repository **with submodules** into a short path (for example `C:\dev\mygame`):

   ```bat
   git clone --recurse-submodules <your-repo-url> C:\dev\mygame
   cd /d C:\dev\mygame
   ```

   If you cloned without `--recurse-submodules`, fetch the engine submodule:

   ```bat
   git submodule update --init --recursive
   ```

3. Build, test, and play from any Command Prompt or PowerShell (after completing [Install the tools](https://labradorengine.com/docs/get-started/prerequisites/)):

   ```bat
   build.cmd
   test.cmd
   play.cmd
   ```

   Or run the CMake presets directly in an **x64 Native Tools Command Prompt**:

   ```bat
   cmake --preset x64-debug
   cmake --build --preset x64-debug
   ctest --preset x64-debug
   out\build\x64-debug\game\MyGame.exe
   ```

## Next steps

- [`game/README.md`](game/README.md) — map of your game's files, targets, and tests.
- [Get Started](https://labradorengine.com/docs/get-started/) — full setup and walkthrough.
- [Make a first change](https://labradorengine.com/docs/get-started/first-change/) — edit `game/states/hello_state.cpp`.
- [Rename your game](https://labradorengine.com/docs/guides/your-name/) — rename `MyGame` targets, window title, and files.
- [Move your engine pin](https://labradorengine.com/docs/guides/move-pin/) — update `external/labrador` to a newer Labrador release.
- [Build for the browser](https://labradorengine.com/docs/guides/browser/) — build and test with Emscripten (`wasm-debug` / `wasm-release`).

## What is included

- `game/` — your game code, zero-window rules library (`MyGameRules`), `doctest` rules tests (`MyGameTests`), hidden startup check (`MyGameSmokeTests`), content manifest, font, and browser shell.
- `external/labrador/` — Labrador `v0.5.0` as a Git submodule (leave engine files unmodified; edit `game/`).
- `.github/workflows/ci.yml` — ready-to-run GitHub Actions workflow that builds and tests `x64-debug` on `windows-latest`.
- `build.cmd`, `test.cmd`, `play.cmd`, `labrador.vsconfig` — optional Windows convenience helpers.
