#!/bin/bash
# Render video từ shot.cpp + sound.py + timeline.json.
#   bash build.sh                    -> <tên-thư-mục>.mp4
#   bash build.sh out.mp4            -> tên file tùy chọn
#   bash build.sh --preview 0,120    -> ảnh PNG nửa cỡ trong preview/
# Cần: clang++ hoặc g++, ffmpeg (drawtext), python3 + numpy, font có dấu.
set -euo pipefail
cd "$(dirname "$0")"
. "$(git rev-parse --show-toplevel)/.claude/skills/lam-video/scripts/may.sh"
ROOT=$(git rev-parse --show-toplevel 2>/dev/null || (cd ../.. && pwd))
INC="$ROOT/.claude/skills/code-to-video-cpp/library/source/96"
[ -f "$INC/bench.hpp" ] || { echo "Không thấy renderer ở $INC. Cài skill code-to-video-cpp trước."; exit 1; }
read W H FPS N < <(python3 -c "import json;d=json.load(open('timeline.json',encoding='utf-8'));print(d['width'],d['height'],d['fps'],d['frames'])")
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
"$CXX" -O3 -ffast-math -std=c++20 -I "$INC" shot.cpp -o "$TMP/shot" -lpthread

if [ "${1:-}" = "--preview" ]; then
  mkdir -p preview
  PW=$((W/2/16*16)) PH=$((H/2/16*16))
  for f in ${2//,/ }; do
    "$TMP/shot" $PW $PH $f 1 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s ${PW}x${PH} -i - preview/$f.png
    echo "preview/$f.png"
  done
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

DUR=$(python3 -c "print($N/$FPS)")
python3 sound.py "$TMP/mix.wav" "$DUR"

VF=$(python3 - "$TMP" <<'PY'
import json, os, sys
tmp = sys.argv[1]
d = json.load(open('timeline.json', encoding='utf-8'))
fonts = {
 'bold': ['/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', '/System/Library/Fonts/Supplemental/Arial Bold.ttf', 'C:/Windows/Fonts/arialbd.ttf', os.path.expanduser('~/Library/Fonts/DejaVuSans-Bold.ttf')],
 'regular': ['/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', '/System/Library/Fonts/Supplemental/Arial.ttf', 'C:/Windows/Fonts/arial.ttf', os.path.expanduser('~/Library/Fonts/DejaVuSans.ttf')],
}
pick = {k: next((f for f in v if os.path.exists(f)), None) for k, v in fonts.items()}
if not all(pick.values()):
    sys.exit('Thiếu font có dấu tiếng Việt (DejaVu Sans).')
esc = lambda p: p.replace('\\', '/').replace(':', '\\:')     # ổ đĩa Windows
pick = {k: esc(v) for k, v in pick.items()}
parts = []
for i, c in enumerate(d.get('captions', [])):
    path = os.path.join(tmp, f'cap{i}.txt')
    open(path, 'w', encoding='utf-8').write(c['text'])
    a, b = c['start'], c['end']
    y = str(c.get('y', '140'))
    if c.get('style') == 'small':
        parts.append(f"drawtext=fontfile='{pick['regular']}':expansion=none:textfile='{esc(path)}':fontsize={c.get('size',20)}:"
                     f"fontcolor=white@0.7:line_spacing=6:text_align=C:x=(w-text_w)/2:y={y}:enable='between(t,{a},{b})'")
    else:
        alpha = f"if(lt(t,{a}),0,if(lt(t,{a}+0.5),(t-{a})/0.5,if(lt(t,{b}-0.5),1,if(lt(t,{b}),({b}-t)/0.5,0))))"
        box = ":box=1:boxcolor=black@0.45:boxborderw=18" if c.get('box', True) else ""
        parts.append(f"drawtext=fontfile='{pick['bold']}':expansion=none:textfile='{esc(path)}':fontsize={c.get('size',44)}:"
                     f"fontcolor=white:line_spacing=12:text_align=C:x=(w-text_w)/2:y={y}{box}:"
                     f"shadowcolor=black@0.6:shadowy=3:alpha='{alpha}'")
print(','.join(parts) or 'null')
PY
)
ffmpeg -loglevel error -y -f concat -safe 0 -i "$TMP/list.txt" -i "$TMP/mix.wav" -vf "$VF" \
  -c:v libx264 -preset slow -crf 18 -pix_fmt yuv420p -c:a aac -b:a 192k -shortest -movflags +faststart "$OUT"
ffprobe -v error -show_entries format=duration -of default=nw=1 "$OUT"
echo "$OUT"
