# AERIPRISM

## Required libraries

These commands are for **64-bit Ubuntu 22.04 (x86_64)**. Update the package index and install the build and download tools before proceeding. [GCC](https://gcc.gnu.org/) · [CMake](https://cmake.org/)

```bash
sudo apt update
sudo apt install build-essential cmake curl ca-certificates xz-utils
```

### Open3D 0.19.0

AERIPRISM uses the C++ SDK to compute ray–mesh intersections with `RaycastingScene` and to visualize meshes and point clouds. Use the Linux x86_64 build with the CXX11 ABI. [Open3D documentation](https://www.open3d.org/docs/0.19.0/getting_started.html)

```bash
archive="open3d-devel-linux-x86_64-cxx11-abi-0.19.0.tar.xz"
sdk_dir="$HOME/.local/opt/open3d-0.19.0"
mkdir -p "$sdk_dir"
curl -fL "https://github.com/isl-org/Open3D/releases/download/v0.19.0/$archive" -o "$archive" &&
  tar -xJf "$archive" --strip-components=1 -C "$sdk_dir"
```

Keep the SDK at this location after building. The executable loads shared libraries from the SDK at startup. The archive also includes oneTBB.

### LLVM libc++

The Open3D binary requires this C++ standard library. APT also installs its dependencies, including libc++abi and libunwind. [libc++ project](https://libcxx.llvm.org/)

```bash
sudo apt install libc++1
```

### OpenGL and X11

Open3D uses OpenGL for rendering and X11 to open the viewer window on Linux. Both `--cloud` and `--mesh` require a graphical session with OpenGL. [OpenGL](https://www.khronos.org/opengl/) · [X.Org](https://www.x.org/wiki/)

```bash
sudo apt install libgl1 libx11-6
```

### libudev and libgomp

The Open3D SDK requires both libraries at runtime. libudev provides access to Linux device information, and libgomp is GCC’s OpenMP runtime. [systemd/udev](https://www.freedesktop.org/software/systemd/man/latest/udev.html) · [GNU libgomp](https://gcc.gnu.org/projects/gomp/)

```bash
sudo apt install libudev1 libgomp1
```

### GoogleTest

GoogleTest is used to build and run the C++ tests. To build only the application, pass `-DBUILD_TESTING=OFF` to the build script. [GoogleTest project](https://google.github.io/googletest/)

```bash
sudo apt install libgtest-dev
```

After installing the dependencies, run the following command from the AERIPRISM repository root. `Open3D_DIR` points to the installed SDK and updates any previous configuration that used a different path.

```bash
./Scripts/build.sh -DOpen3D_DIR="$HOME/.local/opt/open3d-0.19.0/lib/cmake/Open3D"
```

`AGENTS.md` also lists OpenCV and Point Cloud Library (PCL). These libraries will become required once they are integrated into the code and build configuration.
