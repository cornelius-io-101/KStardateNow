# Build & Installation Guide

This document describes how to compile and install **KStardateNow** on Linux systems running **KDE Plasma 6 / Qt 6**.

---

## 1. System Requirements

| Component | Minimum Version | Purpose |
| :--- | :--- | :--- |
| **C++ Compiler** | GCC 11+ / Clang 14+ | C++17 standard support |
| **CMake** | 3.16+ | Build system configuration |
| **Qt 6** | 6.2+ (`Qt6Widgets`) | Graphical user interface & date validation |

### Installing Dependencies

#### Debian / Ubuntu / KDE neon
```bash
sudo apt update
sudo apt install -y build-essential cmake qt6-base-dev
```

#### Fedora / RHEL
```bash
sudo dnf install -y gcc-c++ cmake qt6-qtbase-devel
```

#### Arch Linux / EndeavourOS / Manjaro
```bash
sudo pacman -S --needed base-devel cmake qt6-base
```

#### openSUSE Tumbleweed / Leap
```bash
sudo zypper install -y gcc-c++ cmake qt6-widgets-devel
```

---

## 2. Building (Out-of-Source)

```bash
# 1. Clone the repository
git clone https://github.com/cornelius-io-101/KStardateNow.git
cd KStardateNow

# 2. Configure the build directory
cmake -B build -DCMAKE_BUILD_TYPE=Release

# 3. Compile using all available CPU cores
cmake --build build -j$(nproc)
```

You can run the compiled binary directly without installing:

```bash
./build/KStardateNow
```

---

## 3. System-Wide or Local Installation

### System-Wide Installation (`/usr/local`)
```bash
sudo cmake --install build --prefix /usr/local
sudo gtk-update-icon-cache -f -t /usr/local/share/icons/hicolor 2>/dev/null || true
```

### User-Local Installation (`~/.local` — no `sudo` required)
```bash
cmake --install build --prefix ~/.local
kbuildsycoca6 2>/dev/null || true
```

> **Note:** Make sure `~/.local/bin` is included in your `PATH` environment variable.

---

## 4. Uninstallation

```bash
sudo xargs rm -f < build/install_manifest.txt
```
