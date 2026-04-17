Raylib Starter - NetworkGame

This small example shows how to compile and run a minimal Raylib program (`main.cpp`) that opens a window and runs a simple draw loop.

Requirements
- Linux (instructions below assume a Debian/Ubuntu-like system)
- raylib development library installed (libraylib-dev or built from source)
- g++ (or another C++ compiler)

Quick build (g++)

```bash
# On Debian/Ubuntu you can try:
sudo apt update
sudo apt install libraylib-dev libgl1-mesa-dev build-essential

# Compile
g++ main.cpp -o raylib_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Run
./raylib_app
```

If `libraylib-dev` is not available, follow the raylib build instructions from https://www.raylib.com/ or use your system package manager.

Notes
- The link flags above are the common set used for linking raylib on Linux. If you use CMake, a small CMakeLists.txt could be created instead.
- If compilation fails with undefined references, ensure raylib is installed and the pkgconfig files exist. You can also compile with `pkg-config` to get flags automatically:

```bash
g++ main.cpp -o raylib_app $(pkg-config --cflags --libs raylib)
```

Happy hacking!