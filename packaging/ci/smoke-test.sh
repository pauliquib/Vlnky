#!/usr/bin/env bash
# SPDX-FileCopyrightText: 2026 Pavel Švec
# SPDX-License-Identifier: GPL-2.0-or-later
# Test of the installed package: libraries, QML modules and a picture drawn by the plugin.
#   smoke-test.sh deps            only what the package itself pulled in
#   smoke-test.sh render OUT.png  needs qml, xvfb-run and Mesa
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
package=/usr/share/plasma/wallpapers/org.psvec.vlnky
plugin="$package/contents/ui/org/psvec/vlnky/libvlnkywave.so"

case "${1:-}" in
deps)
  test -f "$package/metadata.json"
  if ldd -r "$plugin" 2>&1 | grep -E 'not found|undefined symbol'; then
    echo "error: the plugin does not fit the installed libraries" >&2
    exit 1
  fi
  status=0
  for module in QtQuick QtQuick/Controls QtQuick/Dialogs QtQuick/Layouts \
      org/kde/kirigami org/kde/kirigami/private org/kde/kquickcontrols \
      org/kde/plasma/core org/kde/plasma/plasmoid org/kde/taskmanager; do
    if compgen -G "/usr/lib*/qt6/qml/$module/qmldir" >/dev/null \
        || compgen -G "/usr/lib/*/qt6/qml/$module/qmldir" >/dev/null; then
      echo "ok       $module"
    elif [[ "$module" == org/kde/plasma/plasmoid ]] \
        && grep -qsa WallpaperItem /usr/lib*/libPlasmaQuick.so.6 /usr/lib/*/libPlasmaQuick.so.6; then
      # Older Plasma 6 (Debian 13) registers this module in the library, without a qmldir file.
      echo "ok       $module (built into libPlasmaQuick)"
    else
      echo "MISSING  $module"
      status=1
    fi
  done
  exit $status
  ;;
render)
  out="$(realpath -m "$2")"
  qml=
  for candidate in /usr/lib64/qt6/bin/qml /usr/lib/qt6/bin/qml /usr/bin/qml6 /usr/bin/qml-qt6; do
    if [[ -x "$candidate" ]]; then qml="$candidate"; break; fi
  done
  test -n "$qml"
  export HOME="${HOME:-/root}" QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QSG_RHI_BACKEND=opengl
  export QT_FORCE_STDERR_LOGGING=1 QT_QUICK_CONTROLS_STYLE=Basic
  timeout 50 xvfb-run -a -s '-screen 0 1280x720x24' "$qml" "$here/smoke.qml" -- "$out"
  python3 -I "$here/check_picture.py" "$out"
  ;;
*)
  echo "usage: $0 deps | render OUT.png" >&2
  exit 2
  ;;
esac
