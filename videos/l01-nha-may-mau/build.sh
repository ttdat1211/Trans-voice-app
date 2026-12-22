#!/bin/bash
# L1, video ngang 1920x1080, 24 fps.  Khung được render rộng hơn 1/30 mỗi chiều rồi cắt lề.
#   bash build.sh --anh 7,86,179           ảnh thử nửa cỡ tại các giây, ghi vào preview/
#   bash build.sh --doan 170 12 out.mp4    đoạn thử nửa cỡ, không tiếng, có chữ
#   bash build.sh                          bản đầy đủ + .srt; cần giong/01.wav ... 08.wav
# Hình lưu theo từng đoạn 10 giây trong .render/ nên bị ngắt thì chạy lại là làm tiếp.
set -euo pipefail
cd "$(dirname "$0")"
. "$(git rev-parse --show-toplevel)/.claude/skills/lam-video/scripts/may.sh"
INC=$(git rev-parse --show-toplevel)/.claude/skills/code-to-video-cpp/library/source/96
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
export MOC=$T/moc.txt CHU=$T/chu.raw; python3 moc.py $MOC; python3 chu.py $CHU $T/chu.hpp
"$CXX" -O3 -ffast-math -std=c++20 -I "$INC" -I "$T" shot.cpp -o $T/shot -lpthread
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
*) for i in 1 2 3 4 5 6 7 8; do ls giong/0$i*.wav >/dev/null 2>&1 || { echo "Thiếu giong/0$i.wav, xem README.md"; exit 1; }; done
  N=$(python3 -c "import moc;s=moc.sections()[-1];print(int((s[0]+s[1])*$FPS))")
  C=.render/$(cat shot.cpp nhamay.hpp chu.py ../chung/*.hpp $MOC | sha1sum | cut -c1-10); mkdir -p $C; W=1920 H=1080 RW=1986 RH=1118
  for ((i=0; i<N; i+=240)); do f=$C/$(printf %06d $i).mp4; echo "file '$(duong "$PWD")/$f'" >> $T/l; [ -s $f ] && continue
    ( raw $i $((i+240>N ? N-i : 240)) -c:v libx264 -preset fast -crf 14 -pix_fmt yuv420p $T/$i.mp4 && mv $T/$i.mp4 $f ) &
    while [ $(jobs -rp | wc -l) -ge ${JOBS:-$(nproc)} ]; do wait -n; done; done; wait
  python3 sound.py $T/mix.wav; python3 captions.py $T 1 > $T/f; python3 phude.py l01-nha-may-mau.srt
  L=$(ffmpeg -hide_banner -nostats -i $T/mix.wav -af loudnorm=I=-14:TP=-1.5:LRA=11:print_format=json -f null - 2>&1 | python3 -c "import sys,json,re;d=json.loads(re.search(r'\{[^{}]*\}',sys.stdin.read())[0]);print(f\"measured_I={d['input_i']}:measured_TP={d['input_tp']}:measured_LRA={d['input_lra']}:measured_thresh={d['input_thresh']}\")")
  ffmpeg -loglevel error -y -f concat -safe 0 -i $T/l -i $T/mix.wav -filter_complex_script $T/f -map '[out]' -map 1:a -c:v libx264 -preset medium -crf 18 \
    -af loudnorm=I=-14:TP=-1.5:LRA=11:$L -ar 48000 -c:a aac -b:a 192k -shortest -movflags +faststart l01-nha-may-mau.mp4
  ffprobe -v error -show_entries format=duration -of default=nw=1 l01-nha-may-mau.mp4;;
esac
