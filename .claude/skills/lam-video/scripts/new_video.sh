#!/bin/bash
# Create videos/<name>/ from the template or from an earlier video.
# Usage: bash new_video.sh <name> [--from videos/<old>] [--frames N]
set -euo pipefail
NAME=${1:?Cách dùng: new_video.sh <tên> [--from videos/<cũ>] [--frames N]}; shift
[[ $NAME =~ ^[a-z0-9-]+$ ]] || { echo "tên chỉ gồm chữ thường không dấu, số và dấu gạch ngang"; exit 1; }
FROM="" FRAMES=""
while [ $# -gt 0 ]; do case $1 in --from) FROM=$2; shift 2;; --frames) FRAMES=$2; shift 2;; *) echo "Không rõ: $1"; exit 1;; esac; done
HERE=$(cd "$(dirname "$0")/.." && pwd)
ROOT=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
OUT="$ROOT/videos/$NAME"
[ -e "$OUT" ] && { echo "Đã có $OUT"; exit 1; }
mkdir -p "$ROOT/videos"
if [ -n "$FROM" ]; then
  cp -r "$ROOT/$FROM" "$OUT"; rm -rf "$OUT"/*.mp4 "$OUT/preview"
  [ -f "$OUT/build.sh" ] || cp "$HERE/templates/video/build.sh" "$OUT/"
  echo "Đã chép $FROM → videos/$NAME (giữ bộ hình, màu, âm thanh; sửa kịch bản và chữ)."
else
  cp -r "$HERE/templates/video" "$OUT"
  echo "Đã tạo videos/$NAME từ mẫu."
fi
if [ -n "$FRAMES" ] && [ -f "$OUT/timeline.json" ]; then
  python3 - "$OUT/timeline.json" "$FRAMES" <<'PY'
import json,sys
p,n=sys.argv[1],int(sys.argv[2]);d=json.load(open(p,encoding='utf-8'));d['frames']=n
json.dump(d,open(p,'w',encoding='utf-8'),ensure_ascii=False,indent=2)
PY
fi
echo "Thử: cd videos/$NAME && bash build.sh --preview 0,120"
