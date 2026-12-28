# Vlnky 1.7 — build, install and usage guide

A KDE Plasma 6 wallpaper that renders the moving wave of the PSP menu (XMB) from a
`system_plugin_bg.rco` file. It also offers XMB month colours, a PS2 (PSX DESR) style wave,
a Svec Studio wave and post-processing for Full HD, 1440p and 4K.

License: GPL-2.0-or-later (`COPYING`). Author: Pavel Švec,
<https://svec-elektro.cz/projekty/psp-xmb-wave/>. A Czech version of this guide is in
`docs/NAVOD.cs.md`.

---

## 1. What the archive contains and what it does not

**Contains:** plugin source code (C++/Qt), shaders, the Plasma package (QML + config), tests,
a preview tool, install and uninstall scripts, and a script to import the original wave.

**Does not contain:** any Sony firmware, any `system_plugin_bg.rco` file or data extracted
from one (meshes, textures, animations). The wallpaper renders files you supply. You can
extract the original wave from an official PSP update yourself (section 5.2). Whoever uses RCO
files from community collections is responsible for their legality.

---

## 2. Install a package (recommended)

You need KDE Plasma 6 (Wayland or X11) and a GPU with OpenGL 3.3 or Vulkan. Download the file for
your distribution from <https://github.com/pauliquib/Vlnky/releases/latest>. All packages are for x86_64.

| Distribution | File |
|---|---|
| Fedora 45 | `vlnky-1.7.0-1.fc45.x86_64.rpm` |
| Fedora 44 | `vlnky-1.7.0-1.fc44.x86_64.rpm` |
| openSUSE Tumbleweed | `vlnky-1.7.0-1.suse.tw.x86_64.rpm` |
| Debian 13 | `vlnky_1.7.0-1_debian13_amd64.deb` |
| Kubuntu / Ubuntu 26.10 | `vlnky_1.7.0-1_ubuntu26.10_amd64.deb` |
| Kubuntu / Ubuntu 26.04 LTS | `vlnky_1.7.0-1_ubuntu26.04_amd64.deb` |
| Arch Linux | `PKGBUILD` |
| other distributions with Plasma 6 and Qt 6.7+ | `vlnky-1.7.0.tar.gz`, see section 3 |

Ubuntu 24.04 LTS has Plasma 5 and is not supported.

Every package is built and tested by GitHub Actions: it is installed into a clean container of the
distribution, its dependencies are checked and it draws a wave with software OpenGL. The packages
are not signed; you can check the download with `sha256sum --check --ignore-missing SHA256SUMS`.

### 2.1 Before you install

If you installed Vlnky earlier with `scripts/install.sh`, remove that copy first. The copy in
`~/.local` takes precedence over the system package, so updates would have no effect:

```bash
bash scripts/uninstall.sh
```

Your wallpaper settings stay. Only the default collection path is removed; if the waves disappear,
pick the collection folder again in the settings.

### 2.2 Install

Run the command in the folder with the downloaded file.

**Fedora**

```bash
sudo dnf install ./vlnky-1.7.0-1.fc45.x86_64.rpm     # Fedora 44: fc44
```

**openSUSE Tumbleweed**

```bash
sudo zypper install --allow-unsigned-rpm ./vlnky-1.7.0-1.suse.tw.x86_64.rpm
```

**Debian 13, Kubuntu / Ubuntu**

```bash
sudo apt install ./vlnky_1.7.0-1_debian13_amd64.deb  # or the ubuntu26.04 / ubuntu26.10 file
```

**Arch Linux** — put `PKGBUILD` into an empty folder and run there:

```bash
makepkg -si
```

Then restart Plasma (on every distribution) and enable the wallpaper as described in section 6:

```bash
systemctl --user restart plasma-plasmashell.service
```

**First start:** the default style is *PSP*, which needs a wave file and draws only the background
without one. Choose **Wave style → Own wave** (or *PS2*, *Svec Studio*) for a wave that works right
away, or add wave files as described in section 5.

### 2.3 Update and remove

- **Update:** install the newer file the same way and restart Plasma.
- **After an upgrade of Qt or of the distribution:** the plugin uses the private API of Qt, so a
  package fits only the Qt version it was built with. The package manager refuses the upgrade or
  offers to remove Vlnky in that case. Install a newer package from the releases page, or build
  from source (section 3). On Arch run `makepkg -sif` again after an update of `qt6-base` to a new
  minor version.
- **Remove:** first switch to another wallpaper, then:

  | Distribution | Command |
  |---|---|
  | Fedora | `sudo dnf remove vlnky` |
  | openSUSE | `sudo zypper remove vlnky` |
  | Debian, Ubuntu | `sudo apt remove vlnky` |
  | Arch | `sudo pacman -R vlnky` |

  The cache stays in `~/.cache/vlnky`; you can delete it.

---

## 3. Build from source

You need Qt **6.7 or newer** (for `QQuickRhiItem`), a C++17 compiler, CMake 3.21+ and the Qt
development packages.

| Distribution | Packages |
|---|---|
| Fedora | `gcc-c++ cmake zlib-devel qt6-qtbase-devel qt6-qtbase-private-devel qt6-qtdeclarative-devel qt6-qtshadertools-devel kf6-kpackage python3` |
| openSUSE Tumbleweed | `gcc-c++ cmake zlib-devel qt6-base-devel qt6-gui-private-devel qt6-concurrent-devel qt6-opengl-devel qt6-test-devel qt6-qml-devel qt6-quick-devel qt6-shadertools-devel python3` |
| Debian 13, Ubuntu 26.04+ | `build-essential cmake zlib1g-dev qt6-base-dev qt6-base-private-dev qt6-declarative-dev qt6-shadertools-dev qt6-shader-baker python3` |
| Arch | `base-devel cmake qt6-base qt6-declarative qt6-shadertools python` |

`rhi/qrhi.h` comes from the private Qt headers. Without them the build uses the bundled copy in
`third_party/rhi` (from Qt 6.6) and CMake prints a warning. That works, but an exact match with the
installed Qt is safer. `kpackagetool6` (installs the Plasma package) usually ships with Plasma.

```bash
tar xzf vlnky-1.7.0.tar.gz
cd vlnky-1.7.0
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
ctest --test-dir build --output-on-failure
```

Output:

- `build/libvlnkywave.so` — QML plugin with the renderer,
- `build/plasma-wallpaper/package/` — the assembled Plasma package,
- `build/vlnky-preview` — preview a wave in a window,
- `build/vlnky-extract` — extract the texture from an RCO (for checking).

`-DVLNKY_COPY_USER_QML_MODULE=OFF` stops the build from copying the QML module to
`~/.local/lib64/qml` (useful for packaging).

Optional tests over a whole wave collection:

```bash
VLNKY_WAVE_COLLECTION="/path/to/collection" cmake -B build
cmake --build build && ctest --test-dir build
```

---

## 4. Install the build (per user)

```bash
bash scripts/install.sh
systemctl --user restart plasma-plasmashell.service
```

The script:

1. builds the project if needed,
2. installs the Plasma package to `~/.local/share/plasma/wallpapers/org.psvec.vlnky/`,
3. copies the QML module to `~/.local/lib64/qml/org/psvec/vlnky/`,
4. if it finds a wave collection, records it as the default and extracts preview textures.

Environment variables:

- `WAVE_COLLECTION=/path/to/collection` — default collection,
- `SKIP_TEXTURE_EXTRACT=1` — skip extracting preview PNGs.

To install for all users instead, configure with `-DCMAKE_INSTALL_PREFIX=/usr
-DVLNKY_COPY_USER_QML_MODULE=OFF` and run `sudo cmake --install build`.

To update, unpack the new archive, run `scripts/install.sh` again and restart Plasma.

---

## 5. Where to get waves

A collection is a plain folder where every wave has its own subfolder with a
`system_plugin_bg.rco` file:

```
My waves/
├── PSP Original (OFW 6.61)/system_plugin_bg.rco
├── My blue/system_plugin_bg.rco
└── …
```

### 5.1 Your own RCO file

Put it into a subfolder of the collection, or use **Import…** in the settings.

### 5.2 The original Sony wave from an official update

Download an official PSP update (`EBOOT.PBP`, 6.61 recommended — archived e.g. at
<https://archive.org/details/psp_ofw_firmwares>) and run:

```bash
bash scripts/import-original-wave.sh /path/to/EBOOT.PBP "/path/to/collection"
```

On first use the script downloads and builds
[pspdecrypt](https://github.com/John-K/pspdecrypt) (GPL-3.0) into
`~/.cache/vlnky/tools`; it needs `git`, `gcc-c++`, `zlib-devel` and `openssl-devel`.
It extracts `flash0:/vsh/resource/system_plugin_bg.rco` from the update and stores it in the
collection as `PSP Original (OFW 6.61)`.

The original wave is white. The colour you remember from the PSP comes from the **XMB colour**
option (section 7).

### 5.3 The PS2 style wave

Needs no file: choose **Wave style → PS2 – PSX (DESR) XMB wave** in the settings.

### 5.4 The Svec Studio wave

Needs no file either: choose **Wave style → Svec Studio wave**. It draws the four layered
"hero waves" of the Sencurio landing page (the same waves used on the svec-studio desktop):
filled silhouettes at the bottom of the screen that slowly scroll sideways and bob.

Pick **Wave colour → Custom colour** to tint it (and the soft aurora glow over the
background) with any colour, like the wave settings in svec-studio. The background itself
comes from the usual *Background* options — e.g. a solid custom colour or a gradient.

### 5.5 The own wave

Needs no file and no collection: choose **Wave style → Own wave** and one of the three shapes in
the **Wave** field: *Blue band*, *Violet ribbon* or *Orange strand*. It is the author's wave from
the screenshots in the README. The program computes its shape, motion and reflection map and draws
it like the PSP waves, so all quality settings apply. The loop takes 90 seconds (at 100 % speed)
and is seamless.

---

## 6. Enable the wallpaper

1. Right-click the desktop → **Configure Desktop and Wallpaper…**
2. **Wallpaper type:** *Vlnky*.
3. **Wave style:** *Own wave*, *PS2* or *Svec Studio* work without any file. For *PSP* set
   **Wave collection** to your collection folder (*Browse…*).
4. **Wave:** pick a wave; a preview appears below.
5. **Apply / OK.**

---

## 7. All settings

### Wave and colours

| Option | Meaning |
|---|---|
| **Wave collection** | Folder with the waves (under *Advanced*; shown automatically when no waves are found). |
| **Wave** | Selected wave (subfolder of the collection). |
| **Wave style** | *PSP* — wave from the RCO file; *PS2* — procedural PSX (DESR) wave, no RCO needed; *Svec Studio* — the layered hero waves from svec-studio, no RCO needed; *Own wave* — the author's own wave in three shapes, no RCO needed. |
| **Wave colour** | *Automatic* — theme/style default; *Custom colour* — freely chosen colour for any wave style. |
| **Brightness** | Brightness of the wave colour: 0 % black, 100 % exactly the picked colour, 200 % almost white. |
| **Look** (*Own wave* only) | *Glowing* — light added to the background (never darker than it); *Solid* — the wave covers the background like fabric, black and grey work too; *Automatic* — dark colours cover, bright ones glow on a dark background. |
| **Transparency** (*Own wave* only) | How much of the background shows through the *Solid* look and dark colours: 0 % opaque, 50 % a translucent veil. |
| **Sheen** (*Own wave* only) | White highlights on the solid wave. |
| **Fade into a second colour** (*Own wave* only) | The colour fades into the second one from left to right. |
| **XMB colour** | *Off* — background from the options below; *Automatic* — colour of the current month as on PSP/PS3; or a fixed month (January silver … December red). |
| **Dim at night** | With an XMB colour: full brightness 12:00–15:00, darkest 22:00–06:00 (by 50%). |
| **Import…** (next to the wave list) | Uses any `.rco` file outside the collection. |
| **Background** | When *XMB colour* is off: solid, gradient (start, end, angle), image, or an image from the wave folder (`screen3.bmp`, `preview.png`, `screenshot.png`). Colours are picked with a colour button (opens a colour picker); *Colour preset* offers ready-made combinations and the arrows swap gradient start and end. |
| **Background → Slideshow** | Cross-fades the images of a folder and its subfolders at the chosen interval, by name or in random order. *Next Background Image* in the desktop menu skips to the next one. |
| **Opacity** | Strength of the wave (0.3–1.0). |
| **Height** | PSP, PS2 and Own wave styles: vertical position of the wave on screen. Svec Studio style: height of the wave band, 30–250 % of the landing-page default. |
| **Speed** | Animation speed, 10–400 % (100 % = original PSP speed). Every slider has a button that resets it to the default. |

### Render quality

Presets set several options at once:

| Preset | Mesh | Supersampling | MSAA | Glow | FPS |
|---|---|---|---|---|---|
| Performance | Medium | 1× | off | off | 30 |
| Balanced | High | 1× | 4× | 30% | 60 |
| Beautiful (Full HD+) | Ultra | 1.5× | 4× | 35% | 60 |
| Maximum (4K) | Ultra | 2× | 8× | 40% | 60 |

| Option | Meaning |
|---|---|
| **Mesh detail** | Surface tessellation: Low 96×28, Medium 168×48, High 264×80, Ultra 400×120 samples. Computed on the CPU. |
| **Supersampling** | The wave is drawn at 1.5× or 2× the resolution and scaled down. The heaviest GPU option (2× at 4K = a 7680×4320 buffer). |
| **Antialiasing** | MSAA 2×/4×/8× for smooth strand edges. |
| **Preset** | Quick quality setup: Performance, Balanced, Beautiful, Maximum. *Custom* = your own combination (shows the advanced options). |
| **Glow** | Soft glow around bright strands. |
| **Vignette** | Darkens the corners. |
| **Smooth (bicubic) reflection texture** | Smooth magnification of the 128×128 texture; without it large monitors show diamond artefacts. |
| **Dithering** | Removes colour banding in dark gradients. |
| **Max FPS** | 15 / 30 / 60 / 120 / 144. On 120–144 Hz monitors the animation is smoother but costs more CPU. |

Recommendation: Full HD → *Balanced* or *Beautiful*; 1440p → *Beautiful*;
4K with a strong GPU → *Maximum*, on integrated graphics *Balanced*.

### Power and performance

| Option | Meaning |
|---|---|
| **Pause animation on battery** | Stops the animation on battery. |
| **Battery saver** | Max 15 FPS, lower mesh, no supersampling, MSAA or bloom. |
| **Adaptive quality** | Lowers the mesh automatically when a frame takes longer than 6 ms. |

### Diagnostics

| Option | Meaning |
|---|---|
| **Show debug overlay** | Shows wave, frame, FPS, tessellation and CPU time top-left. Also `VLNKY_WAVE_DEBUG=1`. |
| **Wireframe mesh** | Shows the surface as a wireframe. |
| **Capture debug screenshots (F12)** | Saves a screenshot to `~/.cache/vlnky/screenshots/`. |

---

## 8. Preview outside Plasma

```bash
build/vlnky-preview -r "/path/to/collection/Wave/system_plugin_bg.rco" --size 1920x1080
build/vlnky-preview --size 1920x1080 --set waveStyle=1 --set backgroundMode=2 --set backgroundTop=#0c76c0
build/vlnky-preview -r wave.rco --set renderScale=2 --set msaaSamples=8 --set bloom=0.4 -g shot.png
```

`--set property=value` sets any `XmbWaveItem` property (`tessLevel`, `renderScale`,
`msaaSamples`, `bloom`, `bicubicTexture`, `dither`, `vignette`, `waveStyle`, `backgroundMode`,
`backgroundTop`, `backgroundBottom`, `ps2WaveColor`, `svecWaveColor`, `svecWaveCustom`,
`waveTint`, `waveTint2`, `waveRecolor`, `waveSolidity`, `waveSheen`, `waveTransparency`, `waveOpacity`, `waveCenterY`, `speed`).
`-g file.png` saves a screenshot and exits.

---

## 9. Uninstall

Installed from a package: see section 2.3. Installed with `scripts/install.sh`:

```bash
bash scripts/uninstall.sh            # keeps the cache
bash scripts/uninstall.sh --purge    # also removes cache, screenshots and helper tools
systemctl --user restart plasma-plasmashell.service
```

Switch to another wallpaper first, otherwise Plasma shows an empty desktop.

---

## 10. Troubleshooting

| Problem | Fix |
|---|---|
| Only the background, no wave | The *PSP* style needs a wave file: choose **Wave style → Own wave** or check the RCO path in settings. Enable *Show debug overlay* and read the log (below). |
| Wave looks wrong after an update | `rm -rf ~/.cache/vlnky/` and restart Plasma. |
| Stutter or high CPU | *Performance* preset, or lower *Mesh detail* and *Max FPS*. |
| GPU struggles at 4K | Lower *Supersampling* to 1× or 1.5×. |
| Plugin does not load | Was plasmashell restarted after install? Does `contents/ui/org/psvec/vlnky/libvlnkywave.so` exist in `/usr/share/plasma/wallpapers/org.psvec.vlnky` (package) or `~/.local/share/plasma/wallpapers/org.psvec.vlnky` (own build)? |
| "version `Qt_6.x_PRIVATE_API` not found" in the log | The plugin was built for another Qt version. Install a newer package or build it again (section 2.3). |
| An update of the package changes nothing | An older copy in `~/.local` takes precedence, see section 2.1. |
| Settings page shows only "Colour" | plasmashell still holds an old plugin in memory. Run `scripts/install.sh` and `systemctl --user restart plasma-plasmashell.service`. |
| CMake warns "rhi/qrhi.h not found" | Install `qt6-qtbase-private-devel` (Fedora) and rebuild. |

Log:

```bash
QT_LOGGING_RULES="xmb.*=true" journalctl --user -f -t plasmashell
```

Categories: `xmb.rco`, `xmb.mesh`, `xmb.anim`, `xmb.render`, `xmb.perf`.

---

## 11. License

This program is free software under the GNU GPL version 2 or (at your option) any later
version (`COPYING`). Third-party parts and attributions are listed in `NOTICE`. PlayStation,
PSP, PS2, PSX and XMB are trademarks of Sony Interactive Entertainment; this project is not
affiliated with Sony.
