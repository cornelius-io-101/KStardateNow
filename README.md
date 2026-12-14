<div align="center">

<img src="assets/kstardatenow.png" alt="KStardateNow Logo" width="128" height="128" />

# KStardateNow

**Hardened *Star Trek: The Next Generation* Stardate Calculator for KDE Plasma & Qt 6.**

[![Qt 6](https://img.shields.io/badge/Qt-6.x-41CD52?style=flat-square&logo=qt&logoColor=white)](https://www.qt.io/)
[![KDE Plasma](https://img.shields.io/badge/KDE-Plasma%206-1D99F3?style=flat-square&logo=kde&logoColor=white)](https://kde.org/)
[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

*Pure 64-Bit Integer Arithmetic · Exact Gregorian Leap-Year Rules · UTC-Based · Zero Floating-Point Drift*

</div>

---

## Preview on KDE Plasma

<div align="center">
  <img src="assets/screenshot-kde-plasma.png" alt="KStardateNow running on KDE Plasma 6 Breeze Dark" width="820" />
  <br />
  <sub><b>KStardateNow</b> running on KDE Plasma 6 (Breeze Dark) with its custom Starfleet delta icon.</sub>
</div>

---

## Features

- **Pure 64-Bit Integer Arithmetic (`qint64`):** Eliminates floating-point inaccuracies and rounding artifacts across all architectures.
- **Exact Gregorian Leap-Year Handling:** Automatically accounts for `31,536,000` seconds (common year) vs. `31,622,400` seconds (leap year).
- **Hardened Input Validation:** Strictly validates ISO-8601 dates (`YYYY-MM-DD`), avoiding octal misinterpretations or silent failure states.
- **Native KDE Integration:** Ships with a FreeDesktop entry (`.desktop`), HiDPI application icon (`.png`), and Wayland-compatible `desktopFileName` mapping.

---

## Mathematical Convention

Because stardates are not formally specified in *Star Trek* canon, **KStardateNow** implements a deterministic engineering convention:

| Parameter | Specification |
| :--- | :--- |
| **Epoch / Reference Point** | `1987-01-01 00:00:00 UTC` $\triangleq$ `41000.000` |
| **Annual Increment** | `+1000.000` per calendar year |
| **Time of Day** | `00:00:00 UTC` of the entered date (`YYYY-MM-DD`) |
| **Output Format** | `XXXXX.YYY` (scaled by a factor of $1000$) |

$$
\text{Stardate} = 41000 + (\text{Year} - 1987) \times 1000 + \left\lfloor \frac{\text{Seconds Since Start of Year} \times 1000}{\text{Seconds in Year}} \right\rfloor \div 1000
$$

---

## Quick Start (Build & Install)

Detailed build and installation instructions for Debian/Ubuntu, Fedora, Arch Linux, and openSUSE are available in **[docs/BUILDING.md](docs/BUILDING.md)**.

```bash
git clone https://github.com/cornelius-io-101/KStardateNow.git
cd KStardateNow

cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
sudo cmake --install build --prefix /usr/local
```

---

## Repository Structure

```text
KStardateNow/
├── assets/
│   ├── kstardatenow.png           # Application icon (512x512)
│   └── screenshot-kde-plasma.png  # KDE Plasma 6 desktop preview
├── docs/
│   └── BUILDING.md                # Detailed build & installation guide
├── src/
│   └── main.cpp                   # Qt 6 / C++17 source code
├── CMakeLists.txt                 # CMake build configuration
├── kstardatenow.desktop           # KDE / FreeDesktop launcher
├── resources.qrc                  # Embedded Qt resources
├── .gitignore                     # Git ignore rules
├── LICENSE                        # MIT License
└── README.md                      # Project documentation
```

---

## License

This project is licensed under the **MIT License** — see [LICENSE](LICENSE) for details.
