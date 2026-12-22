#!/bin/bash
# Create a topic rules skill: .claude/skills/video-<slug>/SKILL.md
# Usage: bash new_topic.sh <slug> "<Tên chủ đề>"
set -euo pipefail
SLUG=${1:?Cách dùng: new_topic.sh <slug> "<Tên chủ đề>"}; NAME=${2:-$1}
[[ $SLUG =~ ^[a-z0-9-]+$ ]] || { echo "slug chỉ gồm chữ thường không dấu, số và dấu gạch ngang"; exit 1; }
HERE=$(cd "$(dirname "$0")/.." && pwd)
ROOT=$(git rev-parse --show-toplevel 2>/dev/null || pwd)
OUT="$ROOT/.claude/skills/video-$SLUG"
[ -e "$OUT" ] && { echo "Đã có $OUT"; exit 1; }
mkdir -p "$OUT"
sed -e "s/{{SLUG}}/$SLUG/g" -e "s/{{NAME}}/$NAME/g" "$HERE/templates/topic-SKILL.md" > "$OUT/SKILL.md"
echo "$OUT/SKILL.md"
