#!/usr/bin/env bash
# Builds "Chrono Trigger: Easy on the Eyes" as an AppImage on this PC:
#
#   bash packaging/linux/make_appimage.sh
#
# Writes ChronoTrigger-EasyOnTheEyes-x86_64.AppImage and its .sha256 into the repository's folder (git ignores both).
# Needs: git, cmake, ninja, python3 with venv, curl; the headers of Vulkan, X11 and ALSA; glslangValidator; nativeshvc beside
# this repository. Everything has to be committed: what is given away is what is on GitHub.
#
# It is compiled by zig's own Clang (one version, into build/release, nothing is installed), against glibc 2.31: so it runs on
# systems from 2020 on, whatever this one has. X11, ALSA and Vulkan are the system's, looked for as the game starts.
#
# None of the game's data goes in: it is built with CT_DATA=OFF, and check_payload.py looks for the ROM's bytes at the end.
set -euo pipefail
cd "$(dirname "$0")/../.."
root=$PWD
engine=$(cd ../nativeshvc && pwd)
work=$root/build/release
app=$work/AppDir
out=$root/ChronoTrigger-EasyOnTheEyes-x86_64.AppImage
rom=$root/references/"Chrono Trigger (USA).sfc"
version=$(cat packaging/linux/VERSION)
id=chrono-trigger-eote
zig_version=0.17.1
stop() { echo "make_appimage.sh: $*" >&2; exit 1; }

if [ "${TRY:-0}" != 1 ]; then
    [ -z "$(git status --porcelain -- native builder packaging)" ] || stop "there are changes that are not committed (TRY=1 builds all the same)"
    [ -z "$(git -C "$engine" status --porcelain)" ] || stop "nativeshvc has changes that are not committed (TRY=1 builds all the same)"
fi
[ -f "$rom" ] || stop "there is no $rom: the last check needs it"
mkdir -p "$work"

# ---- the compiler
if [ ! -x "$work/zig/bin/python" ] || ! "$work/zig/bin/python" -m ziglang version 2>/dev/null | grep -qx "$zig_version"; then
    rm -rf "$work/zig"
    python3 -m venv "$work/zig"
    "$work/zig/bin/python" -m pip install --quiet --disable-pip-version-check "ziglang==$zig_version"
fi
printf '#!/bin/sh\nexec "%s" -m ziglang cc -target x86_64-linux-gnu.2.31 -fno-sanitize=all "$@"\n' "$work/zig/bin/python" > "$work/clang"
chmod +x "$work/clang"

# ---- the game, without data
headers=${HEADERS:-/usr/include}
[ -f "$headers/vulkan/vulkan.h" ] || stop "there are no Vulkan headers in $headers"
cmake -S native/ct -B "$work/game" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="$work/clang" \
    -DNSHVC_ROOT="$engine" -DNSHVC_HOST=linux -DNSHVC_RENDER=vulkan -DNSHVC_VULKAN_INCLUDE="$headers" -DCT_DATA=OFF \
    -DCMAKE_C_FLAGS="-ffile-prefix-map=$root=. -ffile-prefix-map=$engine=nativeshvc" > "$work/cmake.txt"
cmake --build "$work/game"

# ---- the maker of the data. (-ffp-contract=off and no vectors: every processor has to come to the same numbers)
python3 builder/tools/patches.py "$work/field_side_patches.c"
"$work/clang" -std=gnu11 -O2 -s -ffp-contract=off -fno-tree-vectorize -fno-tree-slp-vectorize -ffile-prefix-map="$root"=. \
    -Ibuilder/src/core -Ibuilder/src/convert -Inative/ct/src \
    builder/src/convert/*.c "$work/field_side_patches.c" builder/src/core/md5.c packaging/linux/make_data.c -lpthread -lm -o "$work/ct-data"

# ---- what goes in
rm -rf "$app"
mkdir -p "$app/usr/bin" "$app/usr/share/$id/shaders" "$app/usr/share/doc/$id"
cp "$work/game/ct" "$app/usr/bin/$id"
"$work/zig/bin/python" -m ziglang objcopy --strip-all "$work/game/ct" "$app/usr/bin/$id" 2>/dev/null || strip -o "$app/usr/bin/$id" "$work/game/ct"
cp "$work/ct-data" "$app/usr/bin/"
for s in native/ct/shaders/*.shade; do
    cp "$work/game/shaders/$(basename "$s" .shade).spv" "$app/usr/share/$id/shaders/"
done
cp "$work/game/icon.argb" "$app/usr/share/$id/"
cp packaging/linux/AppRun "$app/AppRun"
cp packaging/linux/$id.desktop "$app/"
echo "X-AppImage-Version=$version" >> "$app/$id.desktop"
cp "$work/game/icon.png" "$app/$id.png"
ln -s $id.png "$app/.DirIcon"
cp LICENSE "$app/usr/share/doc/$id/LICENSE-tools-CC0.txt"
cp "$engine/LICENSE" "$app/usr/share/doc/$id/LICENSE-nativeshvc-AGPL-3.0.txt"
cp "$engine/NOTICE" "$app/usr/share/doc/$id/NOTICE-nativeshvc.txt"
cat > "$app/usr/share/doc/$id/SOURCE.txt" <<EOF
Chrono Trigger: Easy on the Eyes $version. The complete source of what is in this AppImage:

  the game     https://github.com/gabbycat4/ChronoTrigger-EasyOnTheEyes   $(git rev-parse HEAD)
  the engine   https://github.com/gabbycat4/nativeshvc                    $(git -C "$engine" rev-parse HEAD)

It is built by packaging/linux/make_appimage.sh. The engine is under the GNU Affero General Public License 3.0.
None of the game's data is in here: it is made of the player's own cartridge.
EOF
chmod -R u+rwX,go+rX,go-w "$app"
chmod 755 "$app/AppRun" "$app/usr/bin/"*

# ---- the proofs
"$work/ct-data" "$rom" "$work/game.dat" >/dev/null
python3 builder/check_payload.py --data "$rom" "$work/game.dat" --in "$app"
rm -f "$work/game.dat"
[ -z "$(find "$app" -type f \( -iname '*.sfc' -o -iname '*.smc' -o -iname '*.sav' -o -iname '*.dat' -o -iname '*.log' \))" ] || stop "there is a file in it that must not be"
if grep -rlaF -e "$HOME/" "$app"; then stop "those name this PC's folders"; fi

# ---- the AppImage
tool=$work/appimagetool
if [ ! -x "$tool" ]; then
    curl -fsSL -o "$tool" https://github.com/AppImage/appimagetool/releases/download/continuous/appimagetool-x86_64.AppImage
    chmod +x "$tool"
fi
rm -f "$out"
ARCH=x86_64 "$tool" --appimage-extract-and-run --no-appstream "$app" "$out"
(cd "$root" && sha256sum "$(basename "$out")" > "$(basename "$out").sha256")
echo
echo "Built $(basename "$out"), version $version: $(($(stat -c %s "$out") / 1024 / 1024)) MB"
