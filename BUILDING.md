# Building

For developers. This has only been built on one Windows 11 PC.

Tools: Git, CMake, Ninja, glslang and [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) (clang 23.1.7 was used), all on `PATH`. Visual Studio is not needed.
Use a short folder without spaces.

```
git clone https://github.com/Z0mbieee547/KytyPS5-zm-perf engine-src
cd engine-src
git checkout 8ad69de686d526051de71831237e9adb5e853082
git submodule update --init --recursive
git apply --whitespace=nowarn ../engine/amd.patch
git add -A
git commit -m "Yotei PC changes"
cmake -S . -B ../build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DKYTY_BUILD_LAUNCHER=OFF -DKYTY_ENABLE_THINLTO=ON
cmake --build ../build --target kyty_emulator
```

Commit before building: with uncommitted changes the engine turns its shader cache off.
Our own test build also uses profile-guided optimisation (`-DKYTY_PGO_MODE=GEN`, then `USE` with `-DKYTY_PGO_PROFILE=<file>`). The profile is not included.

Put `kyty_emulator.exe` and the DLLs it needs in a folder named `engine-build` next to `play.ps1`, then:

```
pwsh -File play.ps1 -Game <your game folder> -Mode smooth -Render 720
```

`-Mode detail` has no patch file for 900 and 1080 yet.

The first start prepares thousands of shaders and is slow. Frame generation (`-FrameGen`) needs AMD's FSR files, which the engine's `Get-AMD-FSR.cmd` downloads.

`tests/shader-tests.patch` holds the added shader tests, made against the same commit. They were run on a separate test branch, so they may need small fixes beside `amd.patch`.
