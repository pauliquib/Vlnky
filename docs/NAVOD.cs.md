# Vlnky 1.7 — návod k sestavení, instalaci a použití

Tapeta pro KDE Plasma 6, která vykresluje pohyblivou vlnu z menu PSP (XMB) ze souboru
`system_plugin_bg.rco`. Umí i barvy XMB podle měsíce, vlnu ve stylu PS2 (PSX DESR),
vlnu Svec Studio a postprocesing pro Full HD, 1440p a 4K.

Licence: GPL-2.0-or-later (soubor `COPYING`). Autor: Pavel Švec,
<https://svec-elektro.cz/projekty/psp-xmb-wave/>.

---

## 1. Co archiv obsahuje a co ne

**Obsahuje:** zdrojový kód pluginu (C++/Qt), shadery, Plasma balíček (QML + konfigurace),
testy, náhledový nástroj, instalační a odinstalační skript, skript pro import originální vlny.

**Neobsahuje:** žádný firmware Sony, žádné soubory `system_plugin_bg.rco` ani data z nich
(sítě, textury, animace). Tapeta vykresluje soubory, které si dodáte sami. Originální vlnu si
můžete vytáhnout z oficiální aktualizace PSP (kapitola 5.2). Za legálnost souborů RCO z
komunitních sbírek odpovídá ten, kdo je používá.

---

## 2. Instalace z balíčku (doporučeno)

Potřebujete KDE Plasma 6 (Wayland i X11) a grafiku s OpenGL 3.3 nebo Vulkanem. Ze stránky
<https://github.com/pauliquib/Vlnky/releases/latest> si stáhněte soubor pro svou distribuci. Všechny balíčky jsou pro x86_64.

| Distribuce | Soubor |
|---|---|
| Fedora 45 | `vlnky-1.7.0-1.fc45.x86_64.rpm` |
| Fedora 44 | `vlnky-1.7.0-1.fc44.x86_64.rpm` |
| openSUSE Tumbleweed | `vlnky-1.7.0-1.suse.tw.x86_64.rpm` |
| Debian 13 | `vlnky_1.7.0-1_debian13_amd64.deb` |
| Kubuntu / Ubuntu 26.10 | `vlnky_1.7.0-1_ubuntu26.10_amd64.deb` |
| Kubuntu / Ubuntu 26.04 LTS | `vlnky_1.7.0-1_ubuntu26.04_amd64.deb` |
| Arch Linux | `PKGBUILD` |
| ostatní distribuce s Plasmou 6 a Qt 6.7+ | `vlnky-1.7.0.tar.gz`, viz kapitola 3 |

Ubuntu 24.04 LTS má Plasmu 5 a není podporované.

Každý balíček sestavuje a zkouší GitHub Actions: nainstaluje ho do čistého kontejneru dané
distribuce, zkontroluje závislosti a nechá ho vykreslit vlnu se softwarovým OpenGL. Balíčky nejsou
podepsané; stažené soubory ověříte příkazem `sha256sum --check --ignore-missing SHA256SUMS`.

### 2.1 Než začnete

Pokud jste Vlnky dříve instalovali skriptem `scripts/install.sh`, nejdřív tuto kopii odeberte.
Kopie v `~/.local` má přednost před systémovým balíčkem, takže by se aktualizace neprojevily:

```bash
bash scripts/uninstall.sh
```

Nastavení tapety zůstane. Odebere se jen výchozí cesta ke sbírce; pokud vlny zmizí, vyberte složku
se sbírkou v nastavení znovu.

### 2.2 Instalace

Příkaz spusťte ve složce se staženým souborem.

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
sudo apt install ./vlnky_1.7.0-1_debian13_amd64.deb  # nebo soubor ubuntu26.04 / ubuntu26.10
```

**Arch Linux** — soubor `PKGBUILD` dejte do prázdné složky a v ní spusťte:

```bash
makepkg -si
```

Potom (na všech distribucích) restartujte Plasmu a tapetu zapněte podle kapitoly 6:

```bash
systemctl --user restart plasma-plasmashell.service
```

**První spuštění:** výchozí styl je *PSP*, který potřebuje soubor s vlnou a bez něj kreslí jen
pozadí. Vlnu, která funguje hned, dá **Wave style → Own wave** (nebo *PS2*, *Svec Studio*).
Soubory s vlnami přidáte podle kapitoly 5.

### 2.3 Aktualizace a odebrání

- **Aktualizace:** stejným způsobem nainstalujte novější soubor a restartujte Plasmu.
- **Po aktualizaci Qt nebo celé distribuce:** plugin používá neveřejné rozhraní Qt, takže balíček
  platí jen pro verzi Qt, se kterou byl sestaven. Správce balíčků v takovém případě aktualizaci
  odmítne nebo nabídne odebrání Vlnek. Nainstalujte novější balíček ze stránky vydání, nebo plugin
  sestavte ze zdroje (kapitola 3). Na Archu po přechodu `qt6-base` na novou minor verzi spusťte
  znovu `makepkg -sif`.
- **Odebrání:** nejdřív přepněte na jinou tapetu, potom:

  | Distribuce | Příkaz |
  |---|---|
  | Fedora | `sudo dnf remove vlnky` |
  | openSUSE | `sudo zypper remove vlnky` |
  | Debian, Ubuntu | `sudo apt remove vlnky` |
  | Arch | `sudo pacman -R vlnky` |

  Cache zůstane v `~/.cache/vlnky`, můžete ji smazat.

---

## 3. Sestavení ze zdroje

Potřebujete Qt **6.7 nebo novější** (kvůli `QQuickRhiItem`), kompilátor C++17, CMake 3.21+
a vývojové balíčky Qt.

| Distribuce | Balíčky |
|---|---|
| Fedora | `gcc-c++ cmake zlib-devel qt6-qtbase-devel qt6-qtbase-private-devel qt6-qtdeclarative-devel qt6-qtshadertools-devel kf6-kpackage python3` |
| openSUSE Tumbleweed | `gcc-c++ cmake zlib-devel qt6-base-devel qt6-gui-private-devel qt6-concurrent-devel qt6-opengl-devel qt6-test-devel qt6-qml-devel qt6-quick-devel qt6-shadertools-devel python3` |
| Debian 13, Ubuntu 26.04+ | `build-essential cmake zlib1g-dev qt6-base-dev qt6-base-private-dev qt6-declarative-dev qt6-shadertools-dev qt6-shader-baker python3` |
| Arch | `base-devel cmake qt6-base qt6-declarative qt6-shadertools python` |

Soubor `rhi/qrhi.h` patří k neveřejným hlavičkám Qt. Když chybí, sestavení použije přibalenou kopii
z `third_party/rhi` (z Qt 6.6) a CMake vypíše varování. Funguje to, ale přesná shoda
s nainstalovaným Qt je jistější. `kpackagetool6` (instalace Plasma balíčku) bývá součástí Plasmy.

```bash
tar xzf vlnky-1.7.0.tar.gz
cd vlnky-1.7.0
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j"$(nproc)"
ctest --test-dir build --output-on-failure
```

Výsledek:

- `build/libvlnkywave.so` — QML plugin s rendererem,
- `build/plasma-wallpaper/package/` — hotový Plasma balíček,
- `build/vlnky-preview` — náhled vlny v okně,
- `build/vlnky-extract` — vytažení textury z RCO (pro kontrolu).

Volba `-DVLNKY_COPY_USER_QML_MODULE=OFF` zabrání tomu, aby build kopíroval QML modul do
`~/.local/lib64/qml` (hodí se pro balíčkování).

Volitelně testy nad celou sbírkou vln:

```bash
VLNKY_WAVE_COLLECTION="/cesta/ke/sbirce" cmake -B build
cmake --build build && ctest --test-dir build
```

---

## 4. Instalace sestavené verze (pro jednoho uživatele)

```bash
bash scripts/install.sh
systemctl --user restart plasma-plasmashell.service
```

Skript:

1. sestaví projekt, pokud ještě není sestavený,
2. nainstaluje Plasma balíček do `~/.local/share/plasma/wallpapers/org.psvec.vlnky/`,
3. zkopíruje QML modul do `~/.local/lib64/qml/org/psvec/vlnky/`,
4. když najde sbírku vln, zapíše ji jako výchozí a vytáhne náhledové textury.

Proměnné prostředí:

- `WAVE_COLLECTION=/cesta/ke/sbirce` — výchozí sbírka,
- `SKIP_TEXTURE_EXTRACT=1` — přeskočí vytahování náhledových PNG.

Pro všechny uživatele: při konfiguraci přidejte `-DCMAKE_INSTALL_PREFIX=/usr
-DVLNKY_COPY_USER_QML_MODULE=OFF` a spusťte `sudo cmake --install build`.

Aktualizace na novější verzi: rozbalte nový archiv a spusťte znovu `scripts/install.sh`
a restart Plasmy.

---

## 5. Kde vzít vlny

Sbírka je obyčejná složka, ve které má každá vlna vlastní podsložku se souborem
`system_plugin_bg.rco`:

```
Moje vlny/
├── PSP Original (OFW 6.61)/system_plugin_bg.rco
├── Moje modrá/system_plugin_bg.rco
└── …
```

### 5.1 Vlastní soubor RCO

Stačí ho vložit do podsložky sbírky, nebo v nastavení použít **Import…**.

### 5.2 Originální vlna Sony z oficiální aktualizace

Stáhněte si oficiální aktualizaci PSP (`EBOOT.PBP`, doporučeno 6.61 — archivovaná je
např. na <https://archive.org/details/psp_ofw_firmwares>) a spusťte:

```bash
bash scripts/import-original-wave.sh /cesta/k/EBOOT.PBP "/cesta/ke/sbirce"
```

Skript při prvním spuštění stáhne a sestaví nástroj
[pspdecrypt](https://github.com/John-K/pspdecrypt) (GPL-3.0) do
`~/.cache/vlnky/tools`. Potřebuje k tomu `git`, `gcc-c++`, `zlib-devel`
a `openssl-devel`. Z aktualizace rozbalí `flash0:/vsh/resource/system_plugin_bg.rco` a uloží
ho do sbírky jako `PSP Original (OFW 6.61)`.

Originální vlna je bílá. Barvu, kterou znáte z PSP, jí dá volba **XMB colour** (kapitola 7).

### 5.3 Vlna ve stylu PS2

Nepotřebuje žádný soubor, stačí v nastavení zvolit **Wave style → PS2 – PSX (DESR) XMB wave**.

### 5.4 Vlna Svec Studio

Také nepotřebuje žádný soubor: zvolte **Wave style → Svec Studio wave**. Vykresluje čtyři
vrstvy „hero vln“ z landing page Sencurio (stejné vlny jako na ploše svec-studio): vyplněné
siluety dole na obrazovce, které se pomalu posouvají do stran a houpu se.

Přes **Wave colour → Custom colour** jí (a jemnému násvitu pozadí) dáte libovolnou barvu,
jako v nastavení vlny ve svec-studio. Pozadí samotné se řídí běžnými volbami *Background* —
např. vlastní jednobarevná barva nebo přechod.

### 5.5 Vlastní vlna

Nepotřebuje žádný soubor ani sbírku: zvolte **Wave style → Own wave** a v poli **Wave** jeden ze
tří tvarů: *Blue band* (modrý pás), *Violet ribbon* (fialová stuha) nebo *Orange strand*
(oranžový pramen). Je to autorova vlna ze snímků v README. Tvar, pohyb i odraznou texturu počítá
program a kreslí je stejně jako vlny z PSP, takže platí všechna nastavení kvality. Smyčka trvá
90 sekund (při rychlosti 100 %) a navazuje bez skoku.

---

## 6. Zapnutí tapety

1. Pravým tlačítkem na plochu → **Nastavit plochu a tapetu…**
2. **Typ tapety:** *Vlnky*.
3. **Wave style:** *Own wave*, *PS2* a *Svec Studio* fungují bez souborů. Pro *PSP* nastavte
   **Wave collection** na složku se sbírkou (tlačítko *Browse…*).
4. **Wave:** vyberte vlnu. Náhled se ukáže pod výběrem.
5. **Použít / OK.**

---

## 7. Všechna nastavení

### Vlna a barvy

| Volba | Význam |
|---|---|
| **Wave collection** | Složka se sbírkou vln (v sekci *Advanced*; zobrazí se sama, když se žádné vlny nenajdou). |
| **Wave** | Vybraná vlna (podsložka sbírky). |
| **Wave style** | *PSP* — vlna ze souboru RCO; *PS2* — procedurální vlna PSX (DESR), nepotřebuje RCO; *Svec Studio* — vrstvené hero vlny ze svec-studio, nepotřebuje RCO; *Own wave* — vlastní vlna autora ve třech tvarech, nepotřebuje RCO. |
| **Wave colour** | *Automatic* — výchozí barva podle motivu/stylu; *Custom colour* — libovolná barva vlny pro jakýkoli styl. |
| **Brightness** | Jas zvolené barvy: 0 % černá, 100 % přesně vybraná barva, 200 % skoro bílá. |
| **Look** (jen *Own wave*) | *Glowing* — vlna je světlo přičtené k pozadí (nemůže být tmavší než ono); *Solid* — vlna pozadí překrývá jako látka, funguje i černá a šedá; *Automatic* — tmavé barvy překrývají, jasné na tmavém pozadí září. |
| **Transparency** (jen *Own wave*) | Kolik pozadí prosvítá vlnou ve vzhledu *Solid* a u tmavých barev: 0 % neprůhledná, 50 % průsvitný závoj. |
| **Sheen** (jen *Own wave*) | Bílé odlesky na plné vlně. |
| **Fade into a second colour** (jen *Own wave*) | Barva zleva doprava přechází do druhé barvy. |
| **XMB colour** | *Off* — pozadí podle voleb níže; *Automatic* — barva aktuálního měsíce jako na PSP/PS3; nebo pevně jeden z 12 měsíců (leden stříbrná … prosinec červená). |
| **Dim at night** | S barvou XMB: plný jas 12–15 h, nejtmavší 22–6 h (o 50 %). |
| **Import…** (vedle výběru vlny) | Použije libovolný soubor `.rco` mimo sbírku. |
| **Background** | Když je *XMB colour* vypnutá: jednobarevné, přechod (začátek, konec, úhel), obrázek, obrázek ze složky vlny (`screen3.bmp`, `preview.png`, `screenshot.png`), nebo *Slideshow* — obrázky ze složky i podsložek se prolínají v nastaveném intervalu, podle názvu nebo náhodně. Další obrázek vyvoláte v nabídce plochy (*Next Background Image*). Barvy se vybírají tlačítkem s barvou (otevře výběr barvy); *Colour preset* nabízí hotové barevné kombinace a šipky prohodí začátek a konec přechodu. |
| **Opacity** | Síla vlny (0,3–1,0). |
| **Height** | Styly PSP, PS2 a Own wave: svislá poloha vlny na obrazovce. Styl Svec Studio: výška pásma vln, 30–250 % výchozí výšky z landing page. |
| **Speed** | Rychlost animace vlny, 10–400 % (100 % = originál z PSP). Tlačítko vrátí výchozí rychlost. U každého posuvníku je tlačítko pro návrat na výchozí hodnotu. |

### Render quality

Předvolby nastaví několik voleb najednou:

| Předvolba | Mesh | Supersampling | MSAA | Glow | FPS |
|---|---|---|---|---|---|
| Performance | Medium | 1× | vyp. | vyp. | 30 |
| Balanced | High | 1× | 4× | 30 % | 60 |
| Beautiful (Full HD+) | Ultra | 1,5× | 4× | 35 % | 60 |
| Maximum (4K) | Ultra | 2× | 8× | 40 % | 60 |

| Volba | Význam |
|---|---|
| **Mesh detail** | Hustota tesselace plochy: Low 96×28, Medium 168×48, High 264×80, Ultra 400×120 vzorků. Počítá CPU. |
| **Supersampling** | Vlna se kreslí v 1,5× nebo 2× větším rozlišení a pak se zmenší. Nejvíc zatěžuje GPU (2× na 4K = buffer 7680×4320). |
| **Antialiasing** | MSAA 2×/4×/8× pro hladké hrany pramenů. |
| **Preset** | Rychlé nastavení kvality: Performance, Balanced, Beautiful, Maximum. *Custom* = vlastní kombinace (zobrazí pokročilé volby). |
| **Glow** | Měkká záře kolem jasných pramenů. |
| **Vignette** | Ztmavení rohů. |
| **Smooth (bicubic) reflection texture** | Hladké zvětšení textury 128×128; bez něj jsou na velkých monitorech vidět kosočtverce. |
| **Dithering** | Odstraní barevné pruhy v tmavých přechodech. |
| **Max FPS** | 15 / 30 / 60 / 120 / 144. Na monitoru se 120–144 Hz je animace plynulejší, ale víc zatěžuje CPU. |

Doporučení: Full HD → *Balanced* nebo *Beautiful*; 1440p → *Beautiful*;
4K s výkonnou grafikou → *Maximum*, na integrované grafice *Balanced*.

### Napájení a výkon

| Volba | Význam |
|---|---|
| **Pause animation on battery** | Na baterii se animace zastaví. |
| **Battery saver** | Max 15 FPS, nižší mesh, bez supersamplingu, MSAA a bloomu. |
| **Adaptive quality** | Když výpočet snímku trvá déle než 6 ms, automaticky sníží mesh. |

### Diagnostika

| Volba | Význam |
|---|---|
| **Show debug overlay** | Vlevo nahoře ukáže vlnu, snímek, FPS, tesselaci a čas CPU. Také `VLNKY_WAVE_DEBUG=1`. |
| **Wireframe mesh** | Zobrazí drátěný model plochy. |
| **Capture debug screenshots (F12)** | Uloží snímek do `~/.cache/vlnky/screenshots/`. |

---

## 8. Náhled mimo Plasmu

```bash
build/vlnky-preview -r "/cesta/ke/sbirce/Vlna/system_plugin_bg.rco" --size 1920x1080
build/vlnky-preview --size 1920x1080 --set waveStyle=1 --set backgroundMode=2 --set backgroundTop=#0c76c0
build/vlnky-preview -r vlna.rco --set renderScale=2 --set msaaSamples=8 --set bloom=0.4 -g snimek.png
```

`--set vlastnost=hodnota` nastaví libovolnou vlastnost položky `XmbWaveItem`
(`tessLevel`, `renderScale`, `msaaSamples`, `bloom`, `bicubicTexture`, `dither`, `vignette`,
`waveStyle`, `backgroundMode`, `backgroundTop`, `backgroundBottom`, `ps2WaveColor`,
`svecWaveColor`, `svecWaveCustom`, `waveTint`, `waveTint2`, `waveRecolor`, `waveSolidity`, `waveSheen`, `waveTransparency`, `waveOpacity`, `waveCenterY`, `speed`).
`-g soubor.png` uloží snímek a skončí.

---

## 9. Odinstalace

Instalace z balíčku: viz kapitola 2.3. Instalace skriptem `scripts/install.sh`:

```bash
bash scripts/uninstall.sh            # ponechá cache
bash scripts/uninstall.sh --purge    # smaže i cache, snímky a pomocné nástroje
systemctl --user restart plasma-plasmashell.service
```

Před odinstalací přepněte tapetu na jinou, jinak Plasma ukáže prázdnou plochu.

---

## 10. Řešení problémů

| Problém | Řešení |
|---|---|
| Místo vlny je jen pozadí | Styl *PSP* potřebuje soubor s vlnou: zvolte **Wave style → Own wave**, nebo zkontrolujte cestu k RCO v nastavení. Zapněte *Show debug overlay* a podívejte se do logu (níže). |
| Vlna vypadá po aktualizaci divně | `rm -rf ~/.cache/vlnky/` a restart Plasmy. |
| Seká se nebo zatěžuje CPU | Předvolba *Performance* nebo nižší *Mesh detail* a *Max FPS*. |
| Seká se GPU na 4K | Snižte *Supersampling* na 1× nebo 1,5×. |
| Plugin se nenačte | Byl po instalaci restartován plasmashell? Existuje `contents/ui/org/psvec/vlnky/libvlnkywave.so` ve složce `/usr/share/plasma/wallpapers/org.psvec.vlnky` (balíček) nebo `~/.local/share/plasma/wallpapers/org.psvec.vlnky` (vlastní sestavení)? |
| V logu je „version `Qt_6.x_PRIVATE_API` not found“ | Plugin je sestavený pro jinou verzi Qt. Nainstalujte novější balíček, nebo ho sestavte znovu (kapitola 2.3). |
| Aktualizace balíčku nic nezmění | Přednost má starší kopie v `~/.local`, viz kapitola 2.1. |
| V nastavení je jen „Colour“ | plasmashell drží ve paměti starý plugin. Spusť `scripts/install.sh` a `systemctl --user restart plasma-plasmashell.service`. |
| CMake varuje „rhi/qrhi.h not found“ | Doinstalujte `qt6-qtbase-private-devel` (Fedora) a sestavte znovu. |

Log:

```bash
QT_LOGGING_RULES="xmb.*=true" journalctl --user -f -t plasmashell
```

Kategorie: `xmb.rco`, `xmb.mesh`, `xmb.anim`, `xmb.render`, `xmb.perf`.

---

## 11. Licence

Program je svobodný software pod GNU GPL verze 2 nebo (dle vaší volby) jakékoli pozdější
(`COPYING`). Přehled cizích částí a atribucí je v souboru `NOTICE`. PlayStation, PSP, PS2,
PSX a XMB jsou ochranné známky Sony Interactive Entertainment; projekt se Sony nesouvisí.
