#!/bin/bash
# L1, video ngang 1920x1080, 24 fps.  Khung được render rộng hơn 1/30 mỗi chiều rồi cắt lề.
#   bash build.sh --anh 7,86,179           ảnh thử nửa cỡ tại các giây, ghi vào preview/
#   bash build.sh --doan 170 12 out.mp4    đoạn thử nửa cỡ, không tiếng, có chữ
# Bản đầy đủ: thêm khi đã có giong/01.wav ... 08.wav (moc.py tự lấy mốc theo giọng thật).
set -euo pipefail
cd "$(dirname "$0")"
INC=$(git rev-parse --show-toplevel)/.claude/skills/code-to-video-cpp/library/source/96
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
export MOC=$T/moc.txt CHU=$T/chu.raw; python3 moc.py $MOC; python3 chu.py $CHU $T/chu.hpp
$(command -v clang++ || command -v g++) -O3 -ffast-math -std=c++20 -I "$INC" -I "$T" shot.cpp -o $T/shot -lpthread
W=960 H=540 RW=994 RH=560 FPS=24
raw() { "$T/shot" $RW $RH $1 $2 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s ${RW}x${RH} -framerate $FPS -i - -vf crop=$W:$H "${@:3}"; }
case "${1:-}" in
--anh) mkdir -p preview
  one() { mkdir $T/$1; raw $(python3 -c "print(int($1*$FPS))") 1 $T/$1/frame.png; python3 captions.py $T/$1 .5 $1; cp $T/$1/frame.png preview/$1.png; }
  for s in ${2//,/ }; do one $s & while [ $(jobs -rp | wc -l) -ge 4 ]; do wait -n; done; done; wait;;
--doan) a=$(python3 -c "print(int($2*$FPS))") n=$(python3 -c "print(int($3*$FPS))"); k=$(( (n+3)/4 ))
  for i in 0 1 2 3; do raw $((a+i*k)) $k -c:v libx264 -crf 14 -pix_fmt yuv420p $T/$i.mp4 & echo "file '$T/$i.mp4'" >> $T/l; done; wait
  python3 captions.py $T .5 | sed -E "s/\[0:v\]/[in]/; s/^/[0:v]setpts=PTS+$2\/TB[in];/" > $T/f
  ffmpeg -loglevel error -y -f concat -safe 0 -i $T/l -filter_complex_script $T/f -map '[out]' -c:v libx264 -crf 19 -movflags +faststart -output_ts_offset -$2 "$4";;
*) echo "Chưa có giọng đọc: xem README.md"; exit 1;;
esac
