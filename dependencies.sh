#!/bin/sh
set -eu
VP=$(cd "$(dirname "$0")" && pwd)
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

repo() {
    if [ -e "$VP/$1" ]; then echo "already there: $1"; return; fi
    git clone --quiet --no-checkout "$2" "$WORK/repo"
    git -C "$WORK/repo" checkout --quiet "$3"
    mkdir -p "$(dirname "$VP/$1")"; mv "$WORK/repo" "$VP/$1"
    echo "downloaded: $1"
}
file() {
    curl -fsSL -o "$1" "$2"
    echo "$3  $1" | shasum -a 256 -c - >/dev/null || { echo "not the expected version: $2" >&2; exit 1; }
}

repo mods/template https://github.com/0x000NULL/vicehook-plugin-template.git c888cbfce64fc4d258bd981f9f227bb82b519cba
repo ref/vicehook https://github.com/0x000NULL/vicehook.git e3ac8e77be0e904c4bec2809a6dc05cd7fe69f8b
repo ref/vise https://github.com/letilav0/vise.git 55d46f99bba3b9fd47bdf99e0f54cf17b2fecd41

if [ -e "$VP/ref/stb" ]; then echo "already there: ref/stb"; else
    URL=https://raw.githubusercontent.com/nothings/stb/21866938dc8288aec83f31bb02e655a0d3847cd7
    mkdir "$WORK/stb"
    file "$WORK/stb/stb_image.h" $URL/stb_image.h dfc2aadda6295f67f677587773f25e5bf8c8ad427ed0db7c518525c91e72e020
    file "$WORK/stb/stb_truetype.h" $URL/stb_truetype.h 428cfe93520f2aed5e413a220b0db5bba5b17e2ebe5a64e4a8efa9eeeb67ec5f
    mv "$WORK/stb" "$VP/ref/stb"; echo "downloaded: ref/stb"
fi
if [ -e "$VP/ref/selawik" ]; then echo "already there: ref/selawik"; else
    file "$WORK/s.zip" https://github.com/microsoft/Selawik/releases/download/1.01/Selawik_Release.zip 3f62c51e05e3b5a1e6241cf92a371f0be2ea1183aa87b30718bbd40832a8d423
    unzip -qj "$WORK/s.zip" '*selawk.ttf' '*selawksb.ttf' '*selawkb.ttf' -d "$WORK/selawik"
    mv "$WORK/selawik" "$VP/ref/selawik"; echo "downloaded: ref/selawik"
fi
