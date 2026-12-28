# SPDX-FileCopyrightText: 2026 Pavel Švec
# SPDX-License-Identifier: GPL-2.0-or-later
# Fedora and openSUSE Tumbleweed.

# The plugin is private to the wallpaper; do not offer it to other packages.
%global __provides_exclude_from ^%{_datadir}/plasma/wallpapers/.*\\.so$

Name:           vlnky
Version:        1.7.0
Release:        1%{?dist}
Summary:        Animated wave wallpaper for KDE Plasma 6

License:        GPL-2.0-or-later
URL:            https://github.com/pauliquib/Vlnky
Source0:        %{url}/releases/download/v%{version}/%{name}-%{version}.tar.gz

BuildRequires:  cmake
BuildRequires:  gcc-c++
BuildRequires:  cmake(Qt6Concurrent)
BuildRequires:  cmake(Qt6Core)
BuildRequires:  cmake(Qt6Gui)
BuildRequires:  cmake(Qt6OpenGL)
BuildRequires:  cmake(Qt6Qml)
BuildRequires:  cmake(Qt6Quick)
BuildRequires:  cmake(Qt6ShaderTools)
BuildRequires:  cmake(Qt6Test)
BuildRequires:  zlib-devel
%if 0%{?suse_version}
BuildRequires:  qt6-gui-private-devel
Requires:       kf6-kdeclarative-imports
Requires:       kf6-kirigami-imports
Requires:       plasma6-workspace
Requires:       qt6-declarative-imports
%else
BuildRequires:  qt6-qtbase-private-devel
Requires:       kf6-kdeclarative
Requires:       kf6-kirigami
Requires:       libplasma
Requires:       plasma-workspace
Requires:       qt6-qtdeclarative
%endif

%description
KDE Plasma 6 wallpaper plugin with animated waves in the style of the PSP menu
(XMB). It computes its own wave, a PS2 (PSX DESR) style wave and the Svec Studio
wave, and renders waves from system_plugin_bg.rco files supplied by the user.
The background can be a colour, a gradient, an image or a slideshow.
No Sony data is included.

The plugin uses the private API of Qt, so the package fits only the Qt minor
version it was built with.

%prep
%autosetup

%build
export CXXFLAGS="%{optflags}" LDFLAGS="%{?build_ldflags}"
cmake -S . -B build -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=%{_prefix} \
    -DVLNKY_COPY_USER_QML_MODULE=OFF -DVLNKY_REQUIRE_SYSTEM_RHI=ON
cmake --build build %{?_smp_mflags}

%check
ctest --test-dir build --output-on-failure

%install
DESTDIR=%{buildroot} cmake --install build

%files
%license COPYING NOTICE
%doc README.md docs/INSTALL.md docs/NAVOD.cs.md
%dir %{_datadir}/plasma
%dir %{_datadir}/plasma/wallpapers
%{_datadir}/plasma/wallpapers/org.psvec.vlnky

%changelog
* Mon Dec 28 2026 pauliquib - 1.7.0-1
- Background slideshow, solid look and more colour options of the own wave
- Svec Studio wave stays visible on a background of similar brightness

* Wed Dec 23 2026 pauliquib - 1.6.0-1
- Own wave style: computed 3D band in three shapes, no RCO file needed

* Fri Oct  2 2026 pauliquib - 1.5.0-1
- Svec Studio wave style (Sencurio landing hero waves), custom wave colour

* Tue Sep 29 2026 pauliquib - 1.4.1-1
- Custom XMB colour option, fixed empty preview in settings

* Mon Sep 28 2026 pauliquib - 1.4.0-1
- Post-processing pipeline, XMB colours, PS2 style, original wave import
