Animated wave wallpaper for KDE Plasma 6. This is the first release with ready-made packages.

## Download

| Distribution | File | Install |
|---|---|---|
| Fedora 45 | `vlnky-1.7.0-1.fc45.x86_64.rpm` | `sudo dnf install ./vlnky-1.7.0-1.fc45.x86_64.rpm` |
| Fedora 44 | `vlnky-1.7.0-1.fc44.x86_64.rpm` | `sudo dnf install ./vlnky-1.7.0-1.fc44.x86_64.rpm` |
| openSUSE Tumbleweed | `vlnky-1.7.0-1.suse.tw.x86_64.rpm` | `sudo zypper install --allow-unsigned-rpm ./vlnky-1.7.0-1.suse.tw.x86_64.rpm` |
| Debian 13 | `vlnky_1.7.0-1_debian13_amd64.deb` | `sudo apt install ./vlnky_1.7.0-1_debian13_amd64.deb` |
| Kubuntu / Ubuntu 26.10 | `vlnky_1.7.0-1_ubuntu26.10_amd64.deb` | `sudo apt install ./vlnky_1.7.0-1_ubuntu26.10_amd64.deb` |
| Kubuntu / Ubuntu 26.04 LTS | `vlnky_1.7.0-1_ubuntu26.04_amd64.deb` | `sudo apt install ./vlnky_1.7.0-1_ubuntu26.04_amd64.deb` |
| Arch Linux | `PKGBUILD` | `makepkg -si` in an empty folder with the file |
| other | `vlnky-1.7.0.tar.gz` | build from source |

1. If you installed Vlnky with `scripts/install.sh` before, run `bash scripts/uninstall.sh` first.
2. Install the file and run `systemctl --user restart plasma-plasmashell.service`.
3. *Configure Desktop and Wallpaper…* → wallpaper type **Vlnky** → **Wave style → Own wave**. The
   default *PSP* style needs a wave file and draws only the background without one.

The plugin uses the private API of Qt, so a package fits only the Qt version of its distribution
release. Full guide: [English](https://github.com/pauliquib/Vlnky/blob/v1.7.0/docs/INSTALL.md),
[Czech / česky](https://github.com/pauliquib/Vlnky/blob/v1.7.0/docs/NAVOD.cs.md).

## New in 1.7.0

- **Slideshow background**: cross-fades the images of a folder, by name or in random order, with
  *Next Background Image* in the desktop menu.
- **Own wave in any colour**: dark colours and black work too. New options for brightness, look
  (glowing or solid), transparency, sheen and a fade into a second colour.
- **Svec Studio wave** stays visible on a background of similar brightness.
- Fixed: the GPU section of the settings, the build with the private headers of the installed Qt,
  a crash of `vlnky-preview` at exit. `scripts/install.sh` keeps the chosen wave collection.
