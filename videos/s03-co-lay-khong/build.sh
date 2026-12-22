#!/bin/bash
# Render video từ shot.cpp + sound.py + timeline.json.
#   bash build.sh                    -> <tên-thư-mục>.mp4
#   bash build.sh out.mp4            -> tên file tùy chọn
#   bash build.sh --preview 0,120    -> ảnh PNG nửa cỡ trong preview/
# Cần: clang++ hoặc g++, ffmpeg (drawtext), python3 + numpy + pillow.
set -euo pipefail
cd "$(dirname "$0")"
. "$(git rev-parse --show-toplevel)/.claude/skills/lam-video/scripts/may.sh"
ROOT=$(git rev-parse --show-toplevel 2>/dev/null || (cd ../.. && pwd))
INC="$ROOT/.claude/skills/code-to-video-cpp/library/source/96"
[ -f "$INC/bench.hpp" ] || { echo "Không thấy renderer ở $INC. Cài skill code-to-video-cpp trước."; exit 1; }
read W H FPS N < <(python3 -c "import json;d=json.load(open('timeline.json',encoding='utf-8'));print(d['width'],d['height'],d['fps'],d['frames'])")
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
"$CXX" -O3 -ffast-math -std=c++20 -I "$INC" -I ../chung shot.cpp -o "$TMP/shot" -lpthread
export STAMP="$TMP/stamp.raw"; python3 stamp.py "$STAMP"

if [ "${1:-}" = "--preview" ]; then
  mkdir -p preview
  PW=$((W/2)) PH=$((H/2))
  one() { f=$1 D="$TMP/$1"; mkdir -p "$D"
    "$TMP/shot" $PW $PH $f 1 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s ${PW}x${PH} -i - "$D/frame.png"
    python3 captions.py "$D" 0.5 "$(python3 -c "print($f/$FPS)")"; cp "$D/frame.png" preview/$f.png
    echo "preview/$f.png"; }
  for f in ${2//,/ }; do one $f & while [ $(jobs -rp | wc -l) -ge 4 ]; do wait -n; done; done; wait
  exit 0
fi

OUT=${1:-$(basename "$PWD").mp4}
JOBS=${JOBS:-$( (nproc || sysctl -n hw.ncpu) 2>/dev/null || echo 2)}
step=$(( (N + JOBS - 1) / JOBS )); : > "$TMP/list.txt"
for ((s=0; s<N; s+=step)); do
  n=$(( s + step > N ? N - s : step ))
  ( "$TMP/shot" $W $H $s $n | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s ${W}x${H} \
      -framerate $FPS -i - -c:v libx264 -preset fast -crf 14 -pix_fmt yuv420p "$TMP/p$s.mp4" ) &
  echo "file '$TMP/p$s.mp4'" >> "$TMP/list.txt"
done
wait
check=$(cat "$TMP/list.txt" | wc -l); [ "$(ls "$TMP"/p*.mp4 | wc -l)" = "$check" ] || { echo "Thiếu đoạn hình"; exit 1; }

DUR=$(python3 -c "print($N/$FPS)")
python3 sound.py "$TMP/mix.wav" "$DUR"

python3 captions.py "$TMP" 1 > "$TMP/filter.txt"
ffmpeg -loglevel error -y -f concat -safe 0 -i "$TMP/list.txt" -i "$TMP/mix.wav" -filter_complex_script "$TMP/filter.txt" \
  -map '[out]' -map 1:a -c:v libx264 -preset medium -crf 18 -af loudnorm=I=-14:TP=-1.5:LRA=11 -ar 48000 -c:a aac -b:a 192k -shortest -movflags +faststart "$OUT"
ffprobe -v error -show_entries format=duration -of default=nw=1 "$OUT"
echo "$OUT"
