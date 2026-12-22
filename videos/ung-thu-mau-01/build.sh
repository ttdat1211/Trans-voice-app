#!/bin/bash
# Render "Ung thư máu bắt đầu như thế nào?" (45 s, 720x1280, 24 fps, with sound).
# Usage: bash build.sh [output.mp4]     Needs clang++, ffmpeg, python3 + numpy.
set -euo pipefail
cd "$(dirname "$0")"
. "$(git rev-parse --show-toplevel)/.claude/skills/lam-video/scripts/may.sh"
ROOT=$(git rev-parse --show-toplevel)
INC="$ROOT/.claude/skills/code-to-video-cpp/library/source/96"
OUT=${1:-ung-thu-mau-01.mp4}
W=720 H=1280 N=1080 JOBS=${JOBS:-$(nproc)}
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT

"$CXX" -O3 -ffast-math -std=c++20 -I "$INC" cells.cpp -o "$TMP/cells"

# Render in parallel chunks (each process replays the deterministic timeline).
step=$(( (N + JOBS - 1) / JOBS )); : > "$TMP/list.txt"
for ((s=0; s<N; s+=step)); do
  n=$(( s + step > N ? N - s : step ))
  ( "$TMP/cells" $W $H $s $n | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s ${W}x${H} \
      -framerate 24 -i - -c:v libx264 -preset fast -crf 14 -pix_fmt yuv420p "$TMP/p$s.mp4" ) &
  echo "file '$TMP/p$s.mp4'" >> "$TMP/list.txt"
done
wait

python3 sound.py "$TMP/mix.wav"

B=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
R=/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf
cap(){ # file start end y size
  echo "drawtext=fontfile=$B:expansion=none:textfile=captions/$1.txt:fontsize=$5:fontcolor=white:line_spacing=12:text_align=C:x=(w-text_w)/2:y=$4:box=1:boxcolor=black@0.45:boxborderw=18:alpha='if(lt(t,$2),0,if(lt(t,$2+0.5),(t-$2)/0.5,if(lt(t,$3-0.5),1,if(lt(t,$3),($3-t)/0.5,0))))'"
}
small(){ # file start end y
  echo "drawtext=fontfile=$R:expansion=none:textfile=captions/$1.txt:fontsize=20:fontcolor=white@0.7:line_spacing=6:text_align=C:x=(w-text_w)/2:y=$4:enable='between(t,$2,$3)'"
}
VF="$(cap 1 0.6 4.6 140 44),$(cap 2 4.9 9.2 140 42),$(cap 3 9.5 14.6 140 40),$(cap 4 15.0 21.6 140 38),$(cap 5 22.0 30.6 140 42),$(cap 6 31.2 37.6 '(h-text_h)/2' 42),$(cap 7 38.0 45.1 '(h-text_h)/2-80' 46),$(small minh-hoa 0 37.6 h-56),$(small mien-tru 38.0 45.1 h-90)"
ffmpeg -loglevel error -y -f concat -safe 0 -i "$TMP/list.txt" -i "$TMP/mix.wav" -vf "$VF" \
  -c:v libx264 -preset slow -crf 18 -pix_fmt yuv420p -c:a aac -b:a 192k -shortest -movflags +faststart "$OUT"
echo "$OUT"
